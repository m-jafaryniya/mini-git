
#ifndef MINI_GIT_STORAGE_H
#define MINI_GIT_STORAGE_H

#include "storage/Repository.h"

namespace storage {
    bool isInitialized();
    void init();
    void load(Repository& repo);
    void save(const Repository& repo);
}

#endif //MINI_GIT_STORAGE_H