#include "app.hpp"

HistoryEntry::HistoryEntry() : sid(0), items(0) {
}

HistoryEntry::HistoryEntry(const std::string &op, const std::string &vid, int sid)
    : op(op), vid(vid), sid(sid), items(0) {
}

History::History() {
}

void History::record(const HistoryEntry &entry) {
    records.push_back(entry);
    while (static_cast<int>(records.size()) > HISTORY_CAP) {
        records.erase(records.begin());
    }
}

bool History::pop(HistoryEntry &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

int History::depth() const {
    return static_cast<int>(records.size());
}

bool History::empty() const {
    return records.empty();
}

std::vector<std::string> undo_last(Vault &vault, History &history) {
    std::vector<std::string> out;
    HistoryEntry entry;
    if (!history.pop(entry)) {
        out.push_back("UNDO empty");
        return out;
    }
    Volume *vol = vault.find(entry.vid);
    if (vol == NULL) {
        out.push_back("UNDO failed");
        return out;
    }
    if (entry.op == "CREATE") {
        vault.remove(entry.vid);
        out.push_back("UNDO ok");
        return out;
    }
    if (entry.op == "BACKUP" || entry.op == "SNAP") {
        vol->truncate(entry.sid);
        out.push_back("UNDO ok");
        return out;
    }
    out.push_back("UNDO failed");
    return out;
}
