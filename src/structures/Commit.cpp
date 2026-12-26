#include "structures/Commit.h"
#include <ctime>
#include <iostream>

Commit::Commit(int id, const std::string &message, long long timestamp, const DynArray<StagedFile> &files, Commit *parent)
    : id(id), message(message), timestamp(timestamp), files(files), parent(parent), parentId(parent ? parent->id : -1) {}

void Commit::print() const {
    std::time_t t = static_cast<std::time_t>(timestamp);
    char buffer[64];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    std::cout << "Commit " << id << std::endl << "Date : " << buffer << std::endl << "    " << message << std::endl;
}
