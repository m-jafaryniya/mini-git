#include "structures/CommitList.h"
#include "structures/Stack.h"

CommitList::CommitList() : nextId_(1) {}

CommitList::~CommitList() {
    for (int i = 0; i < commits.size(); i++) {
        delete commits[i];
    }
}

int CommitList::indexOf(int id) const {
    for (int i = 0; i < commits.size(); i++) {
        if (commits[i]->id == id) {
            return i;
        }
    }
    return -1;
}

Commit *CommitList::create(const std::string &message, long long timestamp, const DynArray<StagedFile> &files, Commit *parent) {
    Commit* c = new Commit(nextId_++, message, timestamp, files, parent);
    commits.push_back(c);
    return c;
}

Commit *CommitList::addLoaded(int id, const std::string &message, long long timestamp, const DynArray<StagedFile> &files, int parentId, int parent2Id) {
    Commit* c = new Commit(id, message, timestamp, files, nullptr);
    c->parentId = parentId;
    c->parent2Id = parent2Id;
    commits.push_back(c);
    if (id >= nextId_) nextId_ = id + 1;
    return c;
}

void CommitList::resolveParents() {
    for (int i = 0; i < commits.size(); i++) {
        Commit* c = commits[i];
        c->parent = (c->parentId >= 0) ? findById(c->parentId) : nullptr;
        c->parent2 = (c->parent2Id >= 0) ? findById(c->parent2Id) : nullptr;
    }
}

Commit* CommitList::findById(int id) const {
    int i = indexOf(id);
    return i < 0 ? nullptr : commits[i];
}

DynArray<bool> CommitList::reachable(Commit *start) const {
    DynArray<bool> seen;
    for (int i = 0; i < commits.size(); i++) seen.push_back(false);
    Stack<Commit*> stack;
    if (start) stack.push(start);
    while (!stack.isEmpty()) {
        Commit* c = stack.pop();
        int i = indexOf(c->id);
        if (i < 0 || seen[i]) continue;
        seen[i] = true;
        if (c->parent) stack.push(c->parent);
        if (c->parent2) stack.push(c->parent2);
    }
    return seen;
}

Commit *CommitList::findInHistory(Commit *tip, int id) const {
    DynArray<bool> seen = reachable(tip);
    int i = indexOf(id);
    return (i >= 0 && seen[i]) ? commits[i] : nullptr;
}

int CommitList::size() const {
    return commits.size();
}

Commit *CommitList::at(int i) const {
    return commits[i];
}

int CommitList::nextId() const {
    return nextId_;
}

void CommitList::setNextId(int v) {
    nextId_ = v;
}

int CommitList::collectGarbage(const DynArray<Commit *> &roots) {
    DynArray<bool> keep;
    for (int i = 0; i < commits.size(); i++) {
        keep.push_back(false);
    }
    for (int r = 0; r < roots.size(); r++) {
        DynArray<bool> seen = reachable(roots[r]);
        for (int i = 0; i < commits.size(); i++) {
            if (seen[i]) keep[i] = true;
        }
    }
    DynArray<Commit*> survivors;
    int removed = 0;
    for (int i = 0; i < commits.size(); i++) {
        if (keep[i]) survivors.push_back(commits[i]);
        else { delete commits[i]; removed++; }
    }
    commits = survivors;
    return removed;
}
