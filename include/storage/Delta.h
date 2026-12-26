
#ifndef MINI_GIT_DELTA_H
#define MINI_GIT_DELTA_H

#include <string>

namespace delta {

    std::string make(const std::string& base, const std::string& target);

    std::string apply(const std::string& base, const std::string& patch);

}

#endif //MINI_GIT_DELTA_H