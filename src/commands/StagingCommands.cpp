//add, status, commit

#include "commands/Commands.h"
#include "commands/WorkTree.h"
#include "storage/FileUtils.h"
#include "storage/Ignore.h"
#include <ctime>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace commands {

    void add(Repository& repo, const std::string& path) {
        std::filesystem::path p = std::filesystem::path(path).lexically_normal();
        std::string name = p.generic_string();

        if (p.is_absolute() || name.rfind("..", 0) == 0 || name == ".minigit" || name.rfind(".minigit/", 0) == 0) {
            throw std::runtime_error("file must be inside the working directory");
        }
        if (!files::exists(name)) {
            throw std::runtime_error("file not found: " + name);
        }

        if (ignore::isIgnored(name)) {
            std::cout << "ignored by .minigitignore: " << name << std::endl;
            return;
        }

        std::string content = files::read(name);
        StagedFile file = files::describe(name, content);

        Command cmd(CommandType::ADD, name, repo.headId);

        StagedFile* queued = nullptr;
        for (auto it = repo.staging.begin(); it != repo.staging.end(); ++it) {
            if ((*it).name == name) {
                queued = &(*it);
            }
        }

        if (queued) {
            if (queued->checksum == file.checksum) {
                std::cout << "already staged: " << name << std::endl;
                return;
            }

            cmd.files.push_back(*queued);
            *queued = file;
        } else {
            DynArray<StagedFile> tracked = worktree::filesOf(repo.head());
            int i = worktree::indexOf(tracked, name);
            if (i >= 0 && tracked[i].checksum == file.checksum) {
                std::cout << "no changes in: " << name << std::endl;
                return;
            }
            repo.staging.enqueue(file);
        }
        DynArray<StagedFile> committed = worktree::filesOf(repo.head());
        int old = worktree::indexOf(committed, name);
        files::saveObject(content, old >= 0 ? &committed[old] : nullptr);
        repo.history.push(cmd);
        std::cout << "added: " << name << std::endl;
    }

    void status(const Repository& repo) {
        if (repo.currentBranch.empty()) {
            std::cout << "HEAD detached at commit: " << repo.headId << std::endl;
        } else {
            std::cout << "On branch " << repo.currentBranch << std::endl;
        }

        if (repo.staging.isEmpty()) {
            std::cout << "staging area is empty" << std::endl;
            return;
        }

        auto it = repo.staging.begin();
        while (it.hasNext()) {
            const StagedFile& f = it.next();
            std::cout << " " << f.name << "(" << f.size << " bytes, checksum " << f.checksum << ")" << std::endl;
        }
    }

    void commit(Repository& repo, const std::string& message) {
        if (repo.staging.isEmpty()) {
            throw std::runtime_error("nothing to commit");
        }

        Command cmd(CommandType::COMMIT, repo.currentBranch, repo.headId);
        DynArray<StagedFile> snapshot = worktree::filesOf(repo.head());

        while (!repo.staging.isEmpty()) {
            StagedFile f = repo.staging.dequeue();
            cmd.files.push_back(f);
            int i = worktree::indexOf(snapshot, f.name);

            if (i >= 0) snapshot[i] = f;
            else snapshot.push_back(f);
        }

        Commit* c = repo.commits.create(message, static_cast<long long>(std::time(nullptr)), snapshot, repo.head());
        repo.headId = c->id;

        if (!repo.currentBranch.empty()) {
            repo.branches.setTip(repo.currentBranch, c);
        }
        repo.history.push(cmd);
        std::cout << "committed with id " << c->id << std::endl;
    }

}