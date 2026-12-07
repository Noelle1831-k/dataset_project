#include "app.hpp"

void record(Store &store, int kind, const std::string &key, const std::string &dev, int prevLines,
            int prevVersion, long long changed) {
    HistRec rec;
    rec.kind = kind;
    rec.key = key;
    rec.dev = dev;
    rec.prevLines = prevLines;
    rec.prevVersion = prevVersion;
    rec.changed = changed;
    store.history.push_back(rec);
    while (static_cast<int>(store.history.size()) > MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
}

std::string undo(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    if (store.history.empty()) {
        return "ERR EMPTY";
    }
    HistRec rec = store.history.back();
    store.history.pop_back();
    if (rec.kind == KIND_DEV) {
        store.devs.erase(rec.key);
        return "UNDO DEV " + rec.key;
    }
    if (rec.kind == KIND_FILE) {
        store.files.erase(rec.key);
        return "UNDO FILE " + rec.key;
    }
    CodeFile *item = store.code(rec.key);
    if (item == NULL) {
        return "ERR EMPTY";
    }
    item->lines = rec.prevLines;
    item->version = rec.prevVersion;
    item->locked = true;
    item->lock = rec.dev;
    item->patches.clear();
    Dev *dev = store.dev(rec.dev);
    if (dev != NULL) {
        dev->commits -= 1;
        if (dev->commits < 0) {
            dev->commits = 0;
        }
        dev->changed -= rec.changed;
        if (dev->changed < 0) {
            dev->changed = 0;
        }
    }
    store.totalCommits -= 1;
    if (store.totalCommits < 0) {
        store.totalCommits = 0;
    }
    return "UNDO COMMIT " + item->fid;
}
