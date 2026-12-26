
#ifndef MINI_GIT_FILEUTILS_H
#define MINI_GIT_FILEUTILS_H

#include <string>
#include "structures/StagedFile.h"

namespace files {
    std::string read(const std::string& path);
    void write(const std::string& path, const std::string& content);
    bool exists(const std::string& path);
    void remove(const std::string& path);
    unsigned long long checksum(const std::string& content);
    StagedFile describe(const std::string& name, const std::string& content);
    void saveObject(const std::string& content, const StagedFile* base = nullptr);
    std::string loadObject(const StagedFile& file);
}

#endif //MINI_GIT_FILEUTILS_H