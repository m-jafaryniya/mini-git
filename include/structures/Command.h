
#ifndef MINI_GIT_COMMAND_H
#define MINI_GIT_COMMAND_H

#include <string>
#include "DynArray.h"
#include "StagedFile.h"

enum class CommandType { ADD, COMMIT, CHECKOUT, BRANCH, MERGE};

// One record of the history stack (stack<Commands>) used by 'undo'.
//  ADD : arg = file name -> undo : queue.removeLast()
//  COMMIT : prevId = old branch tip id, files = files that were in queue -> undo: tip = prev, refill queue
//  CHECKOUT : prevId = old HEAD id -> undo : HEAD = prevId
//  BRANCH : arg = new branch name -> undo : remove it

struct Command {
    CommandType type;
    std::string arg;
    int prevId;
    DynArray<StagedFile> files;

    Command() : type(CommandType::ADD), arg(""), prevId(-1) {}

    Command(CommandType t, const std::string& a, int p) : type(t), arg(a), prevId(p) {}

};

#endif //MINI_GIT_COMMAND_H