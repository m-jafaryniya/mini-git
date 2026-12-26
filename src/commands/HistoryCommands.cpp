//checkout, branch, log, ls-files

#include "commands/Commands.h"
#include "commands/WorkTree.h"
#include "structures/Sorting.h"
#include <iostream>
#include <stdexcept>

namespace {

    int parseId(const std::string& s) {
        if (s.empty() || s.size() > 9) return -1;
        for (char c : s) {
            if (c < '0' || c > '9') return -1;
        }
        return std::stoi(s);
    }

}

namespace commands {

    void checkout(Repository& repo, const std::string& target) {

        Commit* to = nullptr;
        std::string branch;

        if (Branch* b = repo.branches.find(target)) {
            to = b->tip;
            branch = b->name;
        } else {
            int id = parseId(target);

            to = repo.commits.findInHistory(repo.head(), id);
            for (int i = 0; !to && i < repo.branches.size(); i++) {
                to = repo.commits.findInHistory(repo.branches.at(i).tip, id);
            }
            if (!to) throw std::runtime_error("commit or branch not found: " + target);
        }

        if (!worktree::isClean(repo)) throw std::runtime_error("commit or stash your changes first");
        Command cmd(CommandType::CHECKOUT, repo.currentBranch, repo.headId);
        worktree::sync(repo.head(), to);
        repo.headId = to ? to->id : -1;
        repo.currentBranch = branch;
        repo.history.push(cmd);
        std::cout << "switched to " << target << std::endl;
    }

    void listBranches(const Repository& repo) {

        DynArray<std::string> names = repo.branches.names();
        insertionSort(names);

        for (int i = 0; i<names.size(); i++) {
            std::cout << (names[i] == repo.currentBranch ? "* " : "  ") << names[i] << std::endl;
        }
    }

    void createBranch(Repository& repo, const std::string& name) {

        if (name.empty() || name[0] == '-' || parseId(name) >= 0) {
            throw std::runtime_error("invalid branch name");
        }

        if (!repo.branches.add(name, repo.head())) {
            throw std::runtime_error("branch already exists");
        }

        repo.history.push(Command(CommandType::BRANCH, name, repo.headId));
        std::cout << "branch created: " << name << std::endl;
    }

    void log(const Repository& repo) {

        DynArray<Commit*> roots = repo.branches.tips();
        roots.push_back(repo.head());

        DynArray<Commit*> list;
        for (int i = 0; i < repo.commits.size(); i++) {
            bool keep = false;
            for (int r = 0; r < roots.size() && !keep; r++) {
                keep = repo.commits.reachable(roots[r])[i];
            }
            if (keep) list.push_back(repo.commits.at(i));
        }
        mergeSortCommits(list);
        for (int i = 0; i < list.size(); i++) {
            list[i]->print();
        }
        if (list.empty()) std::cout << "no commits yet" << std::endl;
    }

    void isFilesBySize(const Repository& repo) {

        DynArray<StagedFile> list = worktree::filesOf(repo.head());
        radixSortFilesBySize(list);
        for (int i = 0; i < list.size(); i++) {
            std::cout << list[i].size << "\t" << list[i].name << std::endl;
        }

    }

}