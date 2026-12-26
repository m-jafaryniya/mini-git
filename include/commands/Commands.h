
#ifndef MINI_GIT_COMMANDS_H
#define MINI_GIT_COMMANDS_H

#include <string>
#include "storage/Repository.h"

namespace commands {
    void add(Repository& repo, const std::string& path);

    void status(const Repository& repo);

    void commit(Repository& repo, const std::string& message);

    void checkout(Repository& repo, const std::string& target);

    void listBranches(const Repository& repo);

    void createBranch(Repository& repo, const std::string& name);

    void log(const Repository& repo);

    void isFilesBySize(const Repository& repo);

    void stashPush(Repository& repo);

    void stashPop(Repository& repo);

    void undo(Repository& repo);

    void gc(Repository& repo);

    void merge(Repository& repo, const std::string& branch);

}

#endif //MINI_GIT_COMMANDS_H