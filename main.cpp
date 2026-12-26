#include <exception>
#include <iostream>
#include <string>

#include "commands/Commands.h"
#include "storage/Storage.h"

namespace {

    void usage() {
        std::cout << "usage:\n"
                     "  minigit init\n"
                     "  minigit add <file>\n"
                     "  minigit status\n"
                     "  minigit commit -m \"message\"\n"
                     "  minigit log --order-date\n"
                     "  minigit branch [name]\n"
                     "  minigit checkout <id | branch>\n"
                     "  minigit merge <branch>\n"
                     "  minigit stash [pop]\n"
                     "  minigit undo\n"
                     "  minigit ls-files --sort=size\n"
                     "  minigit gc\n";
    }

    // returns false if the command or its arguments are wrong
    bool run(Repository& repo, int argc, char* argv[]) {
        std::string cmd = argv[1];
        std::string arg = argc > 2 ? argv[2] : "";

        if (cmd == "add" && argc == 3) commands::add(repo, arg);
        else if (cmd == "status" && argc == 2) commands::status(repo);
        else if (cmd == "commit" && argc == 4 && arg == "-m") commands::commit(repo, argv[3]);
        else if (cmd == "log" && (argc == 2 || arg == "--order-date")) commands::log(repo);
        else if (cmd == "branch" && argc == 2) commands::listBranches(repo);
        else if (cmd == "branch" && argc == 3) commands::createBranch(repo, arg);
        else if (cmd == "checkout" && argc == 3) commands::checkout(repo, arg);
        else if (cmd == "merge" && argc == 3) commands::merge(repo, arg);
        else if (cmd == "stash" && argc == 2) commands::stashPush(repo);
        else if (cmd == "stash" && argc == 3 && arg == "pop") commands::stashPop(repo);
        else if (cmd == "undo" && argc == 2) commands::undo(repo);
        else if (cmd == "ls-files" && argc == 3 && arg == "--sort=size") commands::isFilesBySize(repo);
        else if (cmd == "gc" && argc == 2) commands::gc(repo);
        else return false;

        return true;
    }

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        usage();
        return 1;
    }

    try {
        if (std::string(argv[1]) == "init") {
            if (storage::isInitialized()) {
                std::cout << "warning: repository is already initialized" << std::endl;
            } else {
                storage::init();
                std::cout << "initialized empty repository in .minigit" << std::endl;
            }
            return 0;
        }

        if (!storage::isInitialized()) {
            std::cerr << "error: not a minigit repository (run: minigit init)" << std::endl;
            return 1;
        }

        Repository repo;
        storage::load(repo);
        if (!run(repo, argc, argv)) {
            usage();
            return 1;
        }
        storage::save(repo);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}