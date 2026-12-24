#include "structures/Branch.h"

bool BranchList::add(const std::string &name, Commit *tip) {
    if (indexOf(name) >= 0) return false;
    branches_.push_back(Branch(name, tip));
    return true;
}

int BranchList::indexOf(const std::string &name) const {
    for (int i = 0; i < branches_.size(); i++) {
        if (branches_[i].name == name) return i;
    }
    return -1;
}

Branch *BranchList::find(const std::string &name) {
    int i = indexOf(name);
    return i < 0 ? nullptr : &branches_[i];
}

bool BranchList::setTip(const std::string &name, Commit *tip) {
    Branch* b = find(name);
    if (!b) return false;
    b->tip = tip;
    return true;
}

bool BranchList::remove(const std::string &name) {
    int i = indexOf(name);
    if (i < 0) return false;
    branches_.removeAt(i);
    return true;
}

int BranchList::size() const {
    return branches_.size();
}

const Branch& BranchList::at(int i) const {
    return branches_[i];
}

DynArray<std::string> BranchList::names() const {
    DynArray<std::string> r;
    for (int i = 0; i < branches_.size(); i++) {
        r.push_back(branches_[i].name);
    }
    return r;
}

DynArray<Commit *> BranchList::tips() const {
    DynArray<Commit *> r;
    for (int i = 0; i < branches_.size(); i++) {
        r.push_back(branches_[i].tip);
    }
    return r;
}
