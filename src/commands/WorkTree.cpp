#include "commands/WorkTree.h"
#include "storage/FileUtils.h"
#include <stdexcept>

namespace worktree {

    int indexOf(const DynArray<StagedFile> &list, const std::string &name) {
        for (int i = 0; i < list.size(); i++) {
            if (list[i].name == name) {
                return i;
            }
        }
        return -1;
    }

    DynArray<StagedFile> filesOf(const Commit *c) {
        return c ? c->files : DynArray<StagedFile>();
    }

    bool isClean(const Repository &repo) {
        if (!repo.staging.isEmpty()) return false;

        DynArray<StagedFile> tracked = filesOf(repo.head());
        for (int i = 0; i < tracked.size(); i++) {
            if (files::exists(tracked[i].name) && files::checksum(files::read(tracked[i].name)) != tracked[i].checksum) {
                return false;
            }
        }
        return true;
    }

    void sync(const Commit *from, const Commit *to) {

        DynArray<StagedFile> oldFiles = filesOf(from);
        DynArray<StagedFile> newFiles = filesOf(to);

        for (int i = 0; i < newFiles.size(); i++) {
            const StagedFile& f = newFiles[i];
            if (indexOf(oldFiles, f.name) < 0 && files::exists(f.name) && files::checksum(files::read(f.name)) != f.checksum) {
                throw std::runtime_error("untracked file would be over written: "+f.name);
            }
        }
        for (int i = 0; i < oldFiles.size(); i++) {
            if (indexOf(newFiles, oldFiles[i].name) < 0) files::remove(oldFiles[i].name);
        }
        for (int i = 0; i < newFiles.size(); i++) {
            files::write(newFiles[i].name, files::loadObject(newFiles[i]));
        }
    }

}
