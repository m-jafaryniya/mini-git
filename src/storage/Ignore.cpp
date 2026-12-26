#include "storage/Ignore.h"
#include "storage/FileUtils.h"
#include "structures/Sorting.h"
#include <sstream>

namespace {

    bool binarySearch(const DynArray<std::string>& list, const std::string& key) {
        int lo = 0, hi = list.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (list[mid] == key) return true;
            if (list[mid] < key) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
    }

}

namespace ignore {

    bool isIgnored(const std::string& name) {
        if (!files::exists(".minigitignore")) return false;

        std::istringstream in(files::read(".minigitignore"));
        DynArray<std::string> names;
        std::string line;

        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) names.push_back(line);
        }
        insertionSort(names);
        return binarySearch(names, name);
    }

}