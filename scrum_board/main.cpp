#include <QApplication>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include "board.h"

QString ask(QWidget* window, const QString& question) {
    return QInputDialog::getText(window, "Ввод", question);
}

int choose(QWidget* window, const QStringList& items) {
    bool ok = false;
    QString item = QInputDialog::getItem(window, "Выбор", "Выберите:", items, 0, false, &ok);
    return ok ? items.indexOf(item) : -1;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Scrum доска");
    window.resize(1000, 500);
    Board board;

    QLabel* developersLabel = new QLabel;
    QStringList columns = {"Backlog", "Assigned", "InProgress", "Blocked", "Done"};
    QTableWidget* table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels(columns);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto refresh = [&]() {
        QString text = "Разработчики: ";
        for (const auto& name : board.developers)
            text += QString::fromStdString(name) + "   ";
        developersLabel->setText(text);

        table->setRowCount(0);
        table->setRowCount(board.tasks.size());
        for (int i = 0; i < (int)board.tasks.size(); i++) {
            Task task = board.tasks[i];
            QString cell = QString::fromStdString(task.title);
            if (!task.developer.empty())
                cell += " (" + QString::fromStdString(task.developer) + ")";
            table->setItem(i, task.status, new QTableWidgetItem(cell));
        }
    };

    QHBoxLayout* buttons = new QHBoxLayout;

    auto addButton = [&](const QString& name, auto action) {
        QPushButton* button = new QPushButton(name);
        buttons->addWidget(button);
        QObject::connect(button, &QPushButton::clicked, action);
    };

    addButton("Новая доска", [&]() {
        board.clear();
        refresh();
    });
    addButton("Добавить разработчика", [&]() {
        QString name = ask(&window, "Имя разработчика:");
        if (!name.isEmpty()) board.addDeveloper(name.toStdString());
        refresh();
    });
    addButton("Добавить задачу", [&]() {
        QString title = ask(&window, "Название задачи:");
        if (!title.isEmpty()) board.addTask(title.toStdString());
        refresh();
    });
    addButton("Назначить", [&]() {
        int t = table->currentRow();
        if (t < 0 || board.developers.empty()) {
            QMessageBox::warning(&window, "Ошибка", "Нужны разработчик и выбранная задача");
            return;
        }
        QStringList names;
        for (const auto& name : board.developers) names << QString::fromStdString(name);
        board.assignTask(t, choose(&window, names));
        refresh();
    });
    addButton("Изменить статус", [&]() {
        int t = table->currentRow();
        if (t < 0 || board.tasks[t].developer.empty()) {
            QMessageBox::warning(&window, "Ошибка", "Выберите назначенную задачу");
            return;
        }
        board.setStatus(t, choose(&window, columns.mid(1)) + 1);
        refresh();
    });
    addButton("Сохранить", [&]() {
        QString file = ask(&window, "Имя файла (например board.txt):");
        if (!file.isEmpty() && !board.save(file.toStdString()))
            QMessageBox::warning(&window, "Ошибка", "Не удалось сохранить");
    });
    addButton("Загрузить", [&]() {
        QString file = ask(&window, "Имя файла:");
        if (!file.isEmpty() && !board.load(file.toStdString()))
            QMessageBox::warning(&window, "Ошибка", "Не удалось загрузить");
        refresh();
    });

    QVBoxLayout* layout = new QVBoxLayout(&window);
    layout->addLayout(buttons);
    layout->addWidget(developersLabel);
    layout->addWidget(table);

    refresh();
    window.show();
    return app.exec();
}
