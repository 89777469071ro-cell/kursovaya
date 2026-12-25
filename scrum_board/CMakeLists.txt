cmake_minimum_required(VERSION 3.14)
project(ScrumBoard CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)
add_executable(scrum_board main.cpp)
target_link_libraries(scrum_board Qt6::Widgets)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.14.0)
FetchContent_MakeAvailable(googletest)
enable_testing()
add_executable(scrum_tests tests.cpp)
target_link_libraries(scrum_tests GTest::gtest_main)
add_test(NAME scrum_tests COMMAND scrum_tests)
