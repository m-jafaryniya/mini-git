#include "storage/Delta.h"
#include "structures/DynArray.h"
#include <sstream>

namespace {
    DynArray<std::string> splitLines(const std::string& s) {
        DynArray<std::string> lines;
        std::size_t start = 0;
        while (start < s.size()) {
            std::size_t end = s.find('\n', start);
            end = (end == std::string::npos) ? s.size() : end + 1;
            lines.push_back(s.substr(start, end - start));
            start = end;
        }
        return lines;
    }

    void addInsert(std::string& out, const std::string& text) {
        out += "A " + std::to_string(text.size()) + "\n" + text;
    }

}

namespace delta {
    std::string make(const std::string& base, const std::string& target) {
        DynArray<std::string> a = splitLines(base);
        DynArray<std::string> b = splitLines(target);
        std::string out;
        long long n = a.size(), m = b.size();

        if ((n+1)*(m+1) > 4000000) {
            addInsert(out, target);
            return out;
        }

        const int w = static_cast<int>(m+1);
        DynArray<int> lcs;
        for (long long i = 0; i < (n+1)*(m+1); ++i) {
            lcs.push_back(0);
        }
        for (int i = static_cast<int>(n) -1; i >= 0; i--) {
            for (int j = static_cast<int>(m) -1; j >= 0; j--) {
                if (a[i] == b[j]) lcs[i*w+j] = lcs[(i+1)*w+j+1] + 1;
                else {
                    int down = lcs[(i+1)*w+j], right = lcs[i*w+j+1];
                    lcs[i*w+j] = down > right ? down : right;
                }
            }
        }
        int i = 0, j = 0;
        std::string added;
        while (j < m) {
            if (i < n && a[i]==b[j]) {
                if (!added.empty()) {
                    addInsert(out, added);
                    added.clear();
                }
                int start = i;
                while (i < n && j < m && a[i]==b[j]) { i++; j++; }
                out += "C " + std::to_string(start) + " " + std::to_string(i-start) + "\n";
            } else if (i < n && lcs[(i+1)*w+j] >= lcs[i*w+j+1]) {
                i++;
            } else {
                added += b[j++];
            }
        }
        if (!added.empty()) addInsert(out, added);
        return out;
    }

    std::string apply(const std::string& base, const std::string& patch) {
        DynArray<std::string> a = splitLines(base);
        std::istringstream in(patch);
        std::string result;
        char op;
        while (in >> op) {
            if (op == 'C') {
                int start = 0, count = 0;
                in >> start >> count;
                in.get();
                for (int i = start; i < start + count; i++) result += a[i];
            } else {
                std::size_t length = 0;
                in >> length;
                in.get();
                std::string text(length, '\0');
                in.read(&text[0], static_cast<std::streamsize>(length));
                result += text;
            }
        }
        return result;
    }

}