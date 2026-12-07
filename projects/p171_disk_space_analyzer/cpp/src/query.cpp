#include "app.hpp"

#include <string>
#include <vector>

bool matches(const Entry &entry, const std::string &folder, long long minKb) {
    if (entry.size < minKb) {
        return false;
    }
    if (folder == "*") {
        return true;
    }
    return entry.folder == folder;
}

std::vector<Entry> scan(const Store &store, const std::string &folder, long long minKb) {
    std::vector<Entry> picked;
    std::vector<Entry> rows = store.live();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (matches(rows[i], folder, minKb)) {
            picked.push_back(rows[i]);
        }
    }
    return sortEntries(picked);
}

std::vector<std::string> listRows(const Store &store, const std::string &folder, long long minKb) {
    std::vector<Entry> rows = scan(store, folder, minKb);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Entry &entry = rows[i];
        lines.push_back(std::to_string(entry.eid) + " " + entry.name + " " +
                        std::to_string(entry.size) + " " + entry.folder);
    }
    return lines;
}
