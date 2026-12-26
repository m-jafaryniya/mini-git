
#ifndef MINI_GIT_WORKTREE_H
#define MINI_GIT_WORKTREE_H

#include <string>
#include "storage/Repository.h"

namespace worktree {

    int indexOf(const DynArray<StagedFile>& list, const std::string& name);

    DynArray<StagedFile> filesOf(const Commit* c);

    bool isClean(const Repository& repo);

    void sync(const Commit* from, const Commit* to);

}

#endif //MINI_GIT_WORKTREE_H