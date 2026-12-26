
#ifndef MINI_GIT_COMMIT_H
#define MINI_GIT_COMMIT_H

#include <string>
#include "DynArray.h"
#include  "StagedFile.h"

class Commit {
    public:
    int id;
    std::string message;
    long long timestamp;
    DynArray<StagedFile> files;
    Commit* parent;
    int parentId;
    Commit* parent2 = nullptr;
    int parent2Id = -1;
    Commit(int id, const std::string& message, long long timestamp, const DynArray<StagedFile>& files, Commit* parent);
    void print() const;
};

#endif //MINI_GIT_COMMIT_H