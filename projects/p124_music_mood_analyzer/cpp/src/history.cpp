#include "app.hpp"

HistoryEntry::HistoryEntry() : op(""), trackId(""), present(false), snapshot() {
}

HistoryEntry::HistoryEntry(const std::string &opName, const std::string &id, bool had, const Track &pre)
    : op(opName), trackId(id), present(had), snapshot(pre) {
}

History::History() : records(0) {
}

void History::recordAdd(const std::string &trackId, bool present, const Track &pre) {
    push(HistoryEntry("ADD", trackId, present, pre));
}

void History::recordSet(const std::string &trackId, bool present, const Track &pre) {
    push(HistoryEntry("SET", trackId, present, pre));
}

void History::recordDel(const std::string &trackId, bool present, const Track &pre) {
    push(HistoryEntry("DEL", trackId, present, pre));
}

void History::push(const HistoryEntry &entry) {
    if (entries.size() >= 5000) {
        std::vector<HistoryEntry> trimmed;
        for (std::size_t index = 1; index < entries.size(); index += 1) {
            trimmed.push_back(entries[index]);
        }
        entries = trimmed;
    }
    entries.push_back(entry);
    records += 1;
}

int History::depth() const {
    return (int)entries.size();
}

bool History::empty() const {
    return entries.empty();
}

bool History::pop(HistoryEntry &out) {
    if (empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}
