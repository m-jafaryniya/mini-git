//stash, stash pop, undo, __cpp_guaranteed_copy_elision

#include "commands/Commands.h"
#include  "commands/WorkTree.h"
#include "storage/FileUtils.h"
#include <iostream>
#include <stdexcept>

namespace commands {

    void stashPush(Repository& repo) {

        StashEntry entry;
        DynArray<StagedFile> tracked = worktree::filesOf(repo.head());
        DynArray<std::string> names;

        for (int i = 0; i < tracked.size(); i++) {
            names.push_back(tracked[i].name);
        }
        for (auto it = repo.staging.begin(); it != repo.staging.end(); ++it) {
            entry.stagedFiles.push_back(*it);
            if (worktree::indexOf(tracked, (*it).name) < 0) names.push_back((*it).name);
        }
        for (int i = 0; i < names.size(); i++) {
            if (!files::exists(names[i])) continue;
            std::string content = files::read(names[i]);
            int t = worktree::indexOf(tracked, names[i]);
            if (t < 0 || tracked[t].checksum != files::checksum(content)) {
                entry.modifiedFiles.push_back({names[i], content});
            }
        }
        if (entry.stagedFiles.empty() && entry.modifiedFiles.empty()) {
            std::cout << "nothing to stash" << std::endl;
            return;
        }
        repo.stash.push(entry);

        for (int i = 0; i < entry.modifiedFiles.size(); i++) {
            const std::string name = entry.modifiedFiles[i].name;
            int t = worktree::indexOf(tracked, name);
            if (t >= 0) files::write(name, files::loadObject(tracked[t]));
            else files::remove(name);
        }
        repo.staging.clear();
        repo.history.clear();
        std::cout << "changes stashed" << std::endl;
    }

    void stashPop(Repository& repo) {

        if (repo.stash.isEmpty()) throw std::runtime_error("stash is empty");
        if (!worktree::isClean(repo)) throw std::runtime_error("commit or stash your changes first");

        DynArray<StagedFile> tracked = worktree::filesOf(repo.head());
        const StashEntry& top = repo.stash.top();

        for (int i = 0; i < top.modifiedFiles.size(); i++) {
            const FileSnapshot& s = top.modifiedFiles[i];
            if (worktree::indexOf(tracked, s.name) < 0 && files::exists(s.name) && files::read(s.name) != s.content) {
                throw std::runtime_error("untracked file would be overwritten: " + s.name);
            }
        }

        StashEntry entry = repo.stash.pop();
        for (int i = 0; i < entry.modifiedFiles.size(); i++) {
            files::write(entry.modifiedFiles[i].name, entry.modifiedFiles[i].content);
        }
        for (int i = 0; i < entry.stagedFiles.size(); i++) {
            repo.staging.enqueue(entry.stagedFiles[i]);
        }
        repo.history.clear();
        std::cout << "stash restored" << std::endl;

    }

    void undo(Repository& repo) {

        if (repo.history.isEmpty()) throw std::runtime_error("nothing to undo");

        Command cmd = repo.history.top();

        switch (cmd.type) {
            case CommandType::ADD:
                if (cmd.files.empty()) {
                    repo.staging.removeLast();
                } else {
                    for (auto it = repo.staging.begin(); it != repo.staging.end(); ++it) {
                        if ((*it).name == cmd.arg) *it = cmd.files[0];
                    }
                }
                break;

            case CommandType::COMMIT:
                if (!repo.staging.isEmpty()) throw std::runtime_error("staging area must be empty");
                repo.headId = cmd.prevId;
                if (!cmd.arg.empty()) repo.branches.setTip(cmd.arg, repo.head());
                for (int i = 0; i <cmd.files.size(); i++) {
                    repo.staging.enqueue(cmd.files[i]);
                }
                break;

            case CommandType::CHECKOUT:
                if (!worktree::isClean(repo)) throw std::runtime_error("commit or stash your changes first");
                worktree::sync(repo.head(), repo.commits.findById(cmd.prevId));
                repo.headId = cmd.prevId;
                repo.currentBranch = cmd.arg;
                break;

            case CommandType::BRANCH:
                repo.branches.remove(cmd.arg);
                break;

            case CommandType::MERGE:
                if (!worktree::isClean(repo)) throw std::runtime_error("commit or stash your changes first");
                worktree::sync(repo.head(), repo.commits.findById(cmd.prevId));
                repo.headId = cmd.prevId;
                repo.branches.setTip(cmd.arg, repo.head());
                break;
        }
        repo.history.pop();
        std::cout << "last command undone" << std::endl;

    }

    void gc(Repository& repo) {

        DynArray<Commit*> roots = repo.branches.tips();
        roots.push_back(repo.head());
        int removed = repo.commits.collectGarbage(roots);
        repo.history.clear();
        std::cout << removed << " orphan commit(s) removed" << std::endl;

    }

}