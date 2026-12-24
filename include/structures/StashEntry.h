
#ifndef MINI_GIT_STASHENTRY_H
#define MINI_GIT_STASHENTRY_H

#include <string>
#include "DynArray.h"
#include "StagedFile.h"

//Content of one working-directory file saved by 'stash'.
struct FileSnapshot {
    std::string name;
    std::string content;
};

//One element of the stash stack: staging queue + modified files.
struct StashEntry {
    DynArray<StagedFile> stagedFiles;
    DynArray<FileSnapshot> modifiedFiles;
};

#endif //MINI_GIT_STASHENTRY_H