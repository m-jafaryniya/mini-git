#include "storage/FileUtils.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace fs = std::filesystem;

namespace files {
    std::string read(const std::string &path) {
        std::ifstream in(path, std::ios::binary);
        if (!in) {
            throw std::runtime_error("Could not open file " + path);
        }
        return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }

    void write(const std::string &path, const std::string &content) {
        fs::path p(path);
        if (p.has_parent_path()) {
            fs::create_directories(p.parent_path());
        }
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << content;
        out.close();
        if (!out) {
            throw std::runtime_error("Could not write to file " + path);
        }
    }

    bool exists(const std::string &path) {
        return fs::is_regular_file(path);
    }

    void remove(const std::string &path) {
        fs::remove(path);
    }

    unsigned long long checksum(const std::string &content) {
        unsigned long long h = 14695981039346656037ULL;
        for (unsigned char c : content) {
            h ^= c;
            h *= 1099511628211ULL;
        }
        return h;
    }

    StagedFile describe(const std::string &name, const std::string &content) {
        return StagedFile(name, static_cast<long long>(content.size()), checksum(content));
    }

    static std::string objectPath(unsigned long long sum) {
        return "minigit/objects/" + std::to_string(sum);
    }

    void saveObject(const std::string &content) {
        std::string path = objectPath(checksum(content));
        if (!exists(path)) {
            write(path, content);
        }
    }

    std::string loadObject(const StagedFile &file) {
        return read(objectPath(file.checksum));
    }

}
