
#ifndef MINI_GIT_REPOSITORY_H
#define MINI_GIT_REPOSITORY_H

#include <string>
#include "structures/Branch.h"
#include "structures/Command.h"
#include "structures/CommitList.h"
#include "structures/Queue.h"
#include "structures/Stack.h"
#include "structures/StashEntry.h"

struct Repository {
    CommitList commits;
    BranchList branches;
    Queue<StagedFile> staging;
    Stack<Command> history;
    Stack<StashEntry> stash;

    std::string currentBranch = "master";
    int headId = -1;
    Commit* head() const {
        return commits.findById(headId);
    }
};

#endif //MINI_GIT_REPOSITORY_H