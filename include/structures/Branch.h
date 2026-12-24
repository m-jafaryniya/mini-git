
#ifndef MINI_GIT_BRANCH_H
#define MINI_GIT_BRANCH_H

#include <string>
#include "Commit.h"
#include "DynArray.h"

//A branch is only a name + a reference to the last commit of its chain.
struct Branch {
    std::string name;
    Commit* tip;
    Branch() : name(""), tip(nullptr) {}
    Branch(const std::string& n, Commit* t) : name(n), tip(t) {}
};

class BranchList {
    public:
    bool add(const std::string& name, Commit* tip);
    int indexOf(const std::string& name) const;
    Branch* find(const std::string& name);
    bool setTip(const std::string& name, Commit* tip);
    bool remove(const std::string& name);
    int size() const;
    const Branch& at(int i) const;
    DynArray<std::string> names() const;
    DynArray<Commit*> tips() const;

    private:
    DynArray<Branch> branches_;
};

#endif //MINI_GIT_BRANCH_H