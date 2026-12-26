#include "storage/FileUtils.h"
#include "storage/Delta.h"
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
        return ".minigit/objects/" + std::to_string(sum);
    }

    static std::string loadBySum(unsigned long long sum) {
        std::string data = read(objectPath(sum));
        std::size_t eol = data.find('\n');
        if (eol == std::string::npos) throw std::runtime_error("corrupted object");
        std::string body = data.substr(eol + 1);
        if (data[0] == 'F') return body;
        unsigned long long baseSum = std::stoull(data.substr(2, eol - 2));
        return delta::apply(loadBySum(baseSum), body);
    }

    void saveObject(const std::string &content, const StagedFile* base) {
        std::string path = objectPath(checksum(content));
        if (exists(path)) return;
        std::string data = "F\n" + content;
        if (base && exists(objectPath(base->checksum))) {
            std::string d = "D " + std::to_string(base->checksum) + "\n"
            + delta::make(loadBySum(base->checksum), content);
            if (d.size() < data.size()) data = d;
        }
        write(path, data);
    }

    std::string loadObject(const StagedFile &file) {
        return loadBySum(file.checksum);
    }

}
