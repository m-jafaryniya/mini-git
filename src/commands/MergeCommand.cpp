//merge

#include "commands/Commands.h"
#include "commands/WorkTree.h"
#include <ctime>
#include <iostream>
#include <stdexcept>

namespace {

    // newest common ancestor (a child always has a bigger id than its parents)
    Commit* commonAncestor(const Repository& repo, Commit* a, Commit* b) {
        DynArray<bool> fromA = repo.commits.reachable(a);
        DynArray<bool> fromB = repo.commits.reachable(b);
        Commit* best = nullptr;
        for (int i = 0; i < repo.commits.size(); i++) {
            Commit* c = repo.commits.at(i);
            if (fromA[i] && fromB[i] && (!best || c->id > best->id)) best = c;
        }
        return best;
    }

    bool same(const DynArray<StagedFile>& x, int i, const DynArray<StagedFile>& y, int j) {
        if (i < 0 || j < 0) return i < 0 && j < 0;
        return x[i].checksum == y[j].checksum;
    }

    // three-way merge of the file lists; stops on the first conflict
    DynArray<StagedFile> mergeFiles(const Commit* base, const Commit* ours, const Commit* theirs) {
        DynArray<StagedFile> b = worktree::filesOf(base);
        DynArray<StagedFile> result = worktree::filesOf(ours);
        DynArray<StagedFile> t = worktree::filesOf(theirs);

        for (int k = 0; k < t.size(); k++) {
            int o = worktree::indexOf(result, t[k].name);
            int a = worktree::indexOf(b, t[k].name);

            if (o >= 0 && result[o].checksum == t[k].checksum) continue;   // equal on both sides
            if (same(t, k, b, a)) continue;                                // only we changed it
            if (o < 0) result.push_back(t[k]);                             // new file
            else if (same(result, o, b, a)) result[o] = t[k];              // only they changed it
            else throw std::runtime_error("merge conflict in file: " + t[k].name);
        }
        return result;
    }

}

namespace commands {

    void merge(Repository& repo, const std::string& branch) {
        if (repo.currentBranch.empty()) throw std::runtime_error("checkout a branch before merge");
        Branch* other = repo.branches.find(branch);
        if (!other) throw std::runtime_error("branch not found: " + branch);
        if (!worktree::isClean(repo)) throw std::runtime_error("commit or stash your changes first");

        Commit* ours = repo.head();
        Commit* theirs = other->tip;
        Commit* base = commonAncestor(repo, ours, theirs);

        if (!theirs || base == theirs) {
            std::cout << "already up to date" << std::endl;
            return;
        }

        Command cmd(CommandType::MERGE, repo.currentBranch, repo.headId);
        Commit* result = theirs;

        if (base == ours) {
            // fast-forward: no new commit is needed
            worktree::sync(ours, theirs);
        } else {
            DynArray<StagedFile> merged = mergeFiles(base, ours, theirs);
            result = repo.commits.create("merge branch " + branch,
                                         static_cast<long long>(std::time(nullptr)), merged, ours);
            result->parent2 = theirs;
            result->parent2Id = theirs->id;
            worktree::sync(ours, result);
        }

        repo.headId = result->id;
        repo.branches.setTip(repo.currentBranch, result);
        repo.history.push(cmd);
        std::cout << "merged " << branch << " into " << repo.currentBranch << std::endl;
    }

}