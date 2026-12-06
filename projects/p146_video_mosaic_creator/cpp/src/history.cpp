#include "app.hpp"

void history_record(Store &store, const std::string &kind,
                    const std::string &pid, const std::string &cid,
                    const Clip *prior) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.project_id = pid;
    entry.clip_id = cid;
    if (prior != nullptr) {
        entry.has_prior = true;
        entry.prior = *prior;
    }
    store.history.push_back(entry);
}

std::string history_undo(Store &store) {
    if (store.history.empty()) {
        throw CommandError("UNDO_EMPTY");
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    if (entry.kind == "CREATE") {
        store.projects.erase(entry.project_id);
    } else if (entry.kind == "ADD") {
        store.clips.erase(entry.clip_id);
    } else if (entry.has_prior) {
        store.clips[entry.clip_id] = entry.prior;
    }
    return entry.kind;
}
