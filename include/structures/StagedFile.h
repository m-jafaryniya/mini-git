
#ifndef MINI_GIT_STAGEDFILE_H
#define MINI_GIT_STAGEDFILE_H

#include <string>

struct StagedFile {
    std::string name;
    long long size;
    unsigned long long checksum;

    StagedFile() : name(""), size(0), checksum(0) {}

    StagedFile(const std::string& n, long long s, unsigned long long c) : name(n), size(s), checksum(c) {}
};

#endif //MINI_GIT_STAGEDFILE_H