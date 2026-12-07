#include "app.hpp"

std::string handleQuery(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 2)) {
        return "ERR SYNTAX";
    }
    const std::string fid = tokens[1];
    if (!validId(fid)) {
        return "ERR ARG";
    }
    CodeFile *item = store.code(fid);
    if (item == NULL) {
        return "ERR NOTFOUND";
    }
    std::string holder = item->locked ? item->lock : "-";
    return "FILE " + item->fid + " " + item->path + " " + item->owner + " " + std::to_string(item->lines) +
        " v" + std::to_string(item->version) + " lock=" + holder + " patches=" +
        std::to_string(item->patches.size());
}

std::string handleFind(Store &store, const std::vector<std::string> &tokens) {
    if (!expectCount(tokens, 2)) {
        return "ERR SYNTAX";
    }
    const std::string needle = tokens[1];
    if (!validPath(needle)) {
        return "ERR ARG";
    }
    std::vector<CodeFile *> rows;
    std::map<std::string, CodeFile>::iterator it = store.files.begin();
    while (it != store.files.end()) {
        if (it->second.path.find(needle) != std::string::npos) {
            rows.push_back(&it->second);
        }
        ++it;
    }
    std::sort(rows.begin(), rows.end(), [](CodeFile *a, CodeFile *b) {
        if (a->path != b->path) {
            return a->path < b->path;
        }
        return a->fid < b->fid;
    });
    std::string out = "FIND " + std::to_string(rows.size());
    for (std::size_t idx = 0; idx < rows.size(); idx++) {
        out += "\nF " + rows[idx]->fid + " " + rows[idx]->path + " " + std::to_string(rows[idx]->lines) +
            " " + rows[idx]->owner;
    }
    return out;
}
