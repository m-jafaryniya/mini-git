cmake_minimum_required(VERSION 4.1)
project(mini_git)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)
file(GLOB_RECURSE SRC_FILES src/*.cpp)

add_executable(mini_git main.cpp
        include/structures/Queue.h
        include/structures/QueueNode.h
        include/structures/QueueIterator.h
        include/structures/Stack.h
        include/structures/StackNode.h
        include/structures/StackIterator.h
        include/structures/DynArray.h
        include/structures/StagedFile.h
        include/structures/Commit.h
        src/structures/Commit.cpp
        include/structures/CommitList.h
        src/structures/CommitList.cpp
        include/structures/Sorting.h
        src/structures/Sorting.cpp
        include/structures/StashEntry.h
        include/structures/Branch.h
        src/structures/Branch.cpp
        include/structures/Command.h
        include/storage/FileUtils.h
        src/storage/FileUtils.cpp
        include/storage/Repository.h
        include/storage/Storage.h
        src/storage/Storage.cpp
        include/commands/Commands.h
        src/commands/StagingCommands.cpp
        include/commands/WorkTree.h
        src/commands/HistoryCommands.cpp
        src/commands/UndoStashCommands.cpp
        src/commands/WorkTree.cpp
        include/storage/Delta.h
        src/storage/Delta.cpp
        include/storage/Ignore.h
        src/storage/Ignore.cpp
        src/commands/MergeCommand.cpp
)

target_link_options(mini_git PRIVATE -static)
set_target_properties(mini_git PROPERTIES OUTPUT_NAME minigit)

