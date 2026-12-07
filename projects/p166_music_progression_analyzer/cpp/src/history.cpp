#include "app.hpp"

History::History() {
    limit = MAX_HISTORY;
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::record(const std::string &tid, const Track *snapshot) {
    if (limit <= 0) {
        return;
    }
    if (static_cast<int>(entries.size()) >= limit) {
        entries.erase(entries.begin());
    }
    HistoryEntry entry;
    entry.tid = tid;
    entry.has_snapshot = snapshot != nullptr;
    if (snapshot != nullptr) {
        entry.snapshot = snapshot->clone();
    }
    entries.push_back(entry);
}

int History::rollback(Store &store, int count) {
    int applied = 0;
    while (applied < count && !entries.empty()) {
        HistoryEntry entry = entries.back();
        entries.pop_back();
        if (entry.has_snapshot) {
            store.restore(entry.tid, &entry.snapshot);
        } else {
            store.restore(entry.tid, nullptr);
        }
        applied += 1;
    }
    return applied;
}

std::vector<std::string> executeUndo(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return {"ERR ARG"};
    }
    long long steps = 1;
    if (args.size() == 1) {
        if (!parseIntStrict(args[0], steps)) {
            return {"ERR ARG"};
        }
        if (steps < 1 || steps > 64) {
            return {"ERR ARG"};
        }
    }
    if (hist.depth() == 0) {
        return {"ERR NOHIST"};
    }
    int applied = hist.rollback(store, static_cast<int>(steps));
    return {"OK UNDO " + std::to_string(applied) + " " + std::to_string(hist.depth())};
}
