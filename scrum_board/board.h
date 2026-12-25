#pragma once
#include <fstream>
#include <string>
#include <vector>

enum Status { Backlog, Assigned, InProgress, Blocked, Done };

struct Task {
    std::string title;
    std::string developer;
    int status = Backlog;
};

struct Board {
    std::vector<std::string> developers;
    std::vector<Task> tasks;

    void clear() {
        developers.clear();
        tasks.clear();
    }

    void addDeveloper(const std::string& name) {
        developers.push_back(name);
    }

    void addTask(const std::string& title) {
        Task task;
        task.title = title;
        tasks.push_back(task);
    }

    bool assignTask(int t, int d) {
        if (t < 0 || t >= (int)tasks.size()) return false;
        if (d < 0 || d >= (int)developers.size()) return false;
        tasks[t].developer = developers[d];
        tasks[t].status = Assigned;
        return true;
    }

    bool setStatus(int t, int status) {
        if (t < 0 || t >= (int)tasks.size()) return false;
        if (tasks[t].developer.empty()) return false;
        if (status < Assigned || status > Done) return false;
        tasks[t].status = status;
        return true;
    }

    bool save(const std::string& fileName) const {
        std::ofstream out(fileName);
        if (!out) return false;
        out << developers.size() << "\n";
        for (const auto& name : developers) out << name << "\n";
        for (const auto& task : tasks)
            out << task.title << "\n" << task.developer << "\n" << task.status << "\n";
        return true;
    }

    bool load(const std::string& fileName) {
        std::ifstream in(fileName);
        int count = 0;
        if (!(in >> count)) return false;
        in.ignore();
        clear();
        std::string name;
        for (int i = 0; i < count; i++) {
            std::getline(in, name);
            developers.push_back(name);
        }
        Task task;
        while (std::getline(in, task.title)) {
            std::getline(in, task.developer);
            if (!(in >> task.status) || task.status < Backlog || task.status > Done) {
                clear();
                return false;
            }
            in.ignore();
            tasks.push_back(task);
        }
        return true;
    }
};
