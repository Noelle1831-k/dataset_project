#include "app.hpp"

void historyInit(History &hist) {
    hist.entries.clear();
}

long long historyDepth(const History &hist) {
    return (long long)hist.entries.size();
}

void historyRecord(History &hist, const std::string &action,
                   const std::string &fid, long long size,
                   const std::string &path) {
    Action entry;
    entry.action = action;
    entry.id = fid;
    entry.size = size;
    entry.path = path;
    hist.entries.push_back(entry);
}

bool historyCanUndo(const History &hist, long long steps) {
    return steps >= 0 && historyDepth(hist) >= steps;
}

Lines historyUndo(History &hist, Store &store, long long steps) {
    Lines lines;
    if (!historyCanUndo(hist, steps)) {
        return lines;
    }
    for (long long step = 0; step < steps; step += 1) {
        Action entry = hist.entries.back();
        hist.entries.pop_back();
        if (entry.action == "ADD") {
            Record removed;
            bool found = storeRemove(store, entry.id, removed);
            long long size = found ? removed.size : entry.size;
            lines.push_back("ADD " + entry.id + " " + std::to_string(size));
        } else if (entry.action == "UPDATE") {
            long long previous = 0;
            bool found = storeUpdateSize(store, entry.id, entry.size, previous);
            long long size = found ? entry.size : 0;
            lines.push_back("UPDATE " + entry.id + " " + std::to_string(size));
        } else {
            storeRestore(store, entry.id, entry.size, entry.path);
            lines.push_back("DEL " + entry.id + " " + std::to_string(entry.size));
        }
    }
    return lines;
}
