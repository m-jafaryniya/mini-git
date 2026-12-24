#include "structures/CommitList.h"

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

Commit *CommitList::addLoaded(int id, const std::string &message, long long timestamp, const DynArray<StagedFile> &files, int parentId) {
    Commit* c = new Commit(id, message, timestamp, files, nullptr);
    c->parentId = parentId;
    commits.push_back(c);
    if (id >= nextId_) nextId_ = id + 1;
    return c;
}

void CommitList::resolveParents() {
    for (int i = 0; i < commits.size(); i++) {
        Commit* c = commits[i];
        c->parent = (c->parentId >= 0) ? findById(c->parentId) : nullptr;
    }
}

Commit* CommitList::findById(int id) const {
    int i = indexOf(id);
    return i < 0 ? nullptr : commits[i];
}

Commit *CommitList::findInHistory(Commit *tip, int id) const {
    for (Commit* c = tip; c != nullptr; c = c->parent) {
        if (c->id == id) return c;
    }
    return nullptr;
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
    for (int i = 0; i < roots.size(); i++) {
        for (Commit* c = roots[i]; c != nullptr; c = c->parent) {
            int idx = indexOf(c->id);
            if (idx < 0 || keep[idx]) break;
            keep[idx] = true;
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
