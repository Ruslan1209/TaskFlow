cmake_minimum_required(VERSION 3.10)
project(TaskFlow)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task_manager src/main.cpp)

target_include_directories(task_manager PRIVATE src)
