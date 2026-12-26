
#ifndef MINI_GIT_COMMITLIST_H
#define MINI_GIT_COMMITLIST_H

#include <string>
#include "Commit.h"
#include "DynArray.h"

class CommitList {
    public:
    CommitList();

    ~CommitList();

    Commit* create(const std::string& message, long long timestamp, const DynArray<StagedFile>& files, Commit* parent);

    Commit* addLoaded(int id, const std::string& message, long long timestamp, const DynArray<StagedFile>& files, int parentId, int parent2Id);

    void resolveParents();

    Commit* findById(int id) const;

    Commit* findInHistory(Commit* tip, int id) const;

    DynArray<bool> reachable(Commit* start) const;

    int size() const;

    Commit* at(int i) const;

    int nextId() const;

    void setNextId(int v);

    int collectGarbage(const DynArray<Commit*>& roots);

    private:
    DynArray<Commit*> commits;
    int nextId_;
    int indexOf (int id) const;
    CommitList (const CommitList&) = delete;
    CommitList& operator= (const CommitList&) = delete;

};

#endif //MINI_GIT_COMMITLIST_H