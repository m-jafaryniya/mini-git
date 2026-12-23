cmake_minimum_required(VERSION 4.1)
project(mini_git)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)
file(GLOB_RECURSE SRC_FILES src/*.cpp)

add_executable(mini_git main.cpp
        include/structures/Queue.h
        include/structures/QueueNode.h
        include/structures/QueueIterator.h
)
