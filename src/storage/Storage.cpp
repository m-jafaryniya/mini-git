#include "storage/Storage.h"
#include "storage/FileUtils.h"
#include <filesystem>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {
    void putStr(std::ostream& out, const std::string& s) {
        out << s.size() << ' ' << s << std::endl;
    }

    std::string getStr(std::istream& in) {
        std::size_t n = 0;
        if (!(in >> n)) throw std::runtime_error("corrupted repository data");
        in.get();
        std::string s(n, '\0');
        in.read(&s[0], static_cast<std::streamsize>(n));
        return s;
    }

    long long getNum(std::istream& in) {
        long long v = 0;
        if (!(in >> v)) throw std::runtime_error("corrupted repository data");
        return v;
    }

    void putFiles(std::ostream& out, const DynArray<StagedFile>& list) {
        out << list.size() << '\n';
        for (int i = 0; i < list.size(); ++i) {
            putStr(out, list[i].name);
            out << list[i].size << ' ' << list[i].checksum << std::endl;
        }
    }

    DynArray<StagedFile> getFiles(std::istream& in) {
        DynArray<StagedFile> list;
        long long n = getNum(in);
        for (long long i = 0; i < n; ++i) {
            StagedFile f;
            f.name = getStr(in);
            f.size = getNum(in);
            if (!(in >> f.checksum)) throw std::runtime_error("corrupted repository data");
            list.push_back(f);
        }
        return list;
    }

    std::istringstream open(const std::string& name) {
        return std::istringstream(files::read(".minigit/" + name));
    }

    void saveCommits(const Repository& r) {
        std::ostringstream out;
        out << r.commits.nextId() << ' ' << r.commits.size() << '\n';
        for (int i = 0; i < r.commits.size(); ++i) {
            const Commit* c = r.commits.at(i);
            out << c->id << ' ' << (c->parent ? c->parent->id : -1) << ' '
            << (c->parent2 ? c->parent2->id : -1) << ' ' << c->timestamp << '\n';
            putStr(out, c->message);
            putFiles(out, c->files);
        }
        files::write(".minigit/commits", out.str());
    }

    void loadCommits(Repository& r) {
        std::istringstream in = open ("commits");
        int next = static_cast<int>(getNum(in));
        long long n = getNum(in);
        for (long long i = 0; i < n; ++i) {
            int id = static_cast<int>(getNum(in));
            int parentId = static_cast<int>(getNum(in));
            int parent2Id = static_cast<int>(getNum(in));
            long long time = getNum(in);
            std::string message = getStr(in);
            DynArray<StagedFile> list = getFiles(in);
            r.commits.addLoaded(id, message, time, list, parentId, parent2Id);
        }
        r.commits.resolveParents();
        r.commits.setNextId(next);
    }

    void saveHistory(const Repository& r) {
        DynArray<Command> items;
        auto it = r.history.iterator();
        while (it.hasNext()) items.push_back(it.next());
        std::ostringstream out;
        out << items.size() << '\n';
        for (int i = items.size() - 1; i >= 0; i--) {
            out << static_cast<int>(items[i].type) << ' ' << items[i].prevId << '\n';
            putStr(out, items[i].arg);
            putFiles(out, items[i].files);
        }
        files::write(".minigit/undo", out.str());
    }

    void loadHistory(Repository& r) {
        std::istringstream in = open ("undo");
        long long n = getNum(in);
        for (long long i = 0; i < n; ++i) {
            Command c;
            c.type = static_cast<CommandType>(getNum(in));
            c.prevId = static_cast<int>(getNum(in));
            c.arg = getStr(in);
            c.files = getFiles(in);
            r.history.push(c);
        }
    }

    void saveStash(const Repository& r) {
        DynArray<StashEntry> items;
        auto it = r.stash.iterator();
        while (it.hasNext()) items.push_back(it.next());
        std::ostringstream out;
        out << items.size() << '\n';
        for (int i = items.size() - 1; i >= 0; i--) {
            putFiles(out, items[i].stagedFiles);
            out << items[i].modifiedFiles.size() << '\n';
            for (int j = 0; j < items[i].modifiedFiles.size(); ++j) {
                putStr(out, items[i].modifiedFiles[j].name);
                putStr(out, items[i].modifiedFiles[j].content);
            }
        }
        files::write(".minigit/stash", out.str());
    }

    void loadStash(Repository& r) {
        std::istringstream in = open ("stash");
        long long n = getNum(in);
        for (long long i = 0; i < n; i++) {
            StashEntry e;
            e.stagedFiles = getFiles(in);
            long long m = getNum(in);
            for (long long j = 0; j < m; j++) {
                FileSnapshot s;
                s.name = getStr(in);
                s.content = getStr(in);
                e.modifiedFiles.push_back(s);
            }
            r.stash.push(e);
        }
    }

}

namespace storage {
    bool isInitialized() {
        return fs::is_directory(".minigit");
    }

    void init() {
        fs::create_directories(".minigit/objects");
        Repository repo;
        repo.branches.add("master", nullptr);
        save(repo);
    }

    void load(Repository& r) {
        loadCommits(r);
        std::istringstream head = open ("HEAD");
        r.headId = static_cast<int>(getNum(head));
        r.currentBranch = getStr(head);
        std::istringstream branches = open ("branches");
        long long n = getNum(branches);
        for (long long i = 0; i < n; i++) {
            std::string name = getStr(branches);
            int tip = static_cast<int>(getNum(branches));
            r.branches.add(name, r.commits.findById(tip));
        }
        std::istringstream queue = open ("queue");
        DynArray<StagedFile> staged = getFiles(queue);
        for (int i = 0; i < staged.size(); i++) r.staging.enqueue(staged[i]);
        loadHistory(r);
        loadStash(r);
    }

    void save(const Repository& r) {
        saveCommits(r);
        std::ostringstream head;
        head << r.headId << '\n';
        putStr(head, r.currentBranch);
        files::write(".minigit/HEAD", head.str());
        std::ostringstream branches;
        branches << r.branches.size() << '\n';
        for (int i = 0; i < r.branches.size(); i++) {
            const Branch& b = r.branches.at(i);
            putStr(branches, b.name);
            branches << (b.tip ? b.tip->id : -1) << '\n';
        }
        files::write(".minigit/branches", branches.str());
        DynArray<StagedFile> staged;
        for (auto it = r.staging.begin(); it != r.staging.end(); ++it) {
            staged.push_back(*it);
        }
        std::ostringstream queue;
        putFiles(queue, staged);
        files::write(".minigit/queue", queue.str());
        saveHistory(r);
        saveStash(r);
    }
}
