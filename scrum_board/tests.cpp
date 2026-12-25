#include <gtest/gtest.h>
#include "board.h"

TEST(Board, AddDeveloperAndTask) {
    Board b;
    b.addDeveloper("Ivan");
    b.addTask("Task");
    ASSERT_EQ(b.developers.size(), 1u);
    ASSERT_EQ(b.tasks.size(), 1u);
    EXPECT_EQ(b.tasks[0].status, Backlog);
    EXPECT_EQ(b.tasks[0].developer, "");
}

TEST(Board, AssignTask) {
    Board b;
    b.addDeveloper("Ivan");
    b.addTask("Task");
    EXPECT_TRUE(b.assignTask(0, 0));
    EXPECT_EQ(b.tasks[0].developer, "Ivan");
    EXPECT_EQ(b.tasks[0].status, Assigned);
}

TEST(Board, AssignWrongNumbers) {
    Board b;
    b.addTask("Task");
    EXPECT_FALSE(b.assignTask(0, 0));
    EXPECT_FALSE(b.assignTask(5, 0));
}

TEST(Board, ChangeStatus) {
    Board b;
    b.addDeveloper("Ivan");
    b.addTask("Task");
    b.assignTask(0, 0);
    EXPECT_TRUE(b.setStatus(0, InProgress));
    EXPECT_TRUE(b.setStatus(0, Blocked));
    EXPECT_TRUE(b.setStatus(0, Done));
    EXPECT_EQ(b.tasks[0].status, Done);
    EXPECT_FALSE(b.setStatus(0, Backlog));
}

TEST(Board, NotAssignedCannotMove) {
    Board b;
    b.addTask("Task");
    EXPECT_FALSE(b.setStatus(0, Done));
}

TEST(Board, Clear) {
    Board b;
    b.addDeveloper("Ivan");
    b.addTask("Task");
    b.clear();
    EXPECT_TRUE(b.developers.empty());
    EXPECT_TRUE(b.tasks.empty());
}

TEST(Board, SaveAndLoad) {
    Board a;
    a.addDeveloper("Ivan");
    a.addTask("First task");
    a.addTask("Second");
    a.assignTask(0, 0);
    ASSERT_TRUE(a.save("test.txt"));

    Board b;
    ASSERT_TRUE(b.load("test.txt"));
    ASSERT_EQ(b.tasks.size(), 2u);
    EXPECT_EQ(b.developers[0], "Ivan");
    EXPECT_EQ(b.tasks[0].title, "First task");
    EXPECT_EQ(b.tasks[0].developer, "Ivan");
    EXPECT_EQ(b.tasks[0].status, Assigned);
    EXPECT_EQ(b.tasks[1].developer, "");
}

TEST(Board, LoadBadFile) {
    Board b;
    EXPECT_FALSE(b.load("no_such_file.txt"));
    std::ofstream("bad.txt") << "abc\n";
    EXPECT_FALSE(b.load("bad.txt"));
}
