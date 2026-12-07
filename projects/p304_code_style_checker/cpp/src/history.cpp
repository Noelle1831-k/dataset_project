#include "app.hpp"

namespace app {

HistoryEntry::HistoryEntry() : has_before(false) {}

History::History(std::size_t cap) : limit(cap) {}

void History::record(const std::string &action, const std::string &file_id, const CodeFile *before) {
    HistoryEntry entry;
    entry.action = action;
    entry.file_id = file_id;
    if (before != nullptr) {
        entry.before = before->copy();
        entry.has_before = true;
    }
    entries.push_back(entry);
    while (entries.size() > limit) {
        entries.erase(entries.begin());
    }
}

bool History::pop(HistoryEntry &entry) {
    if (entries.empty()) {
        return false;
    }
    entry = entries.back();
    entries.pop_back();
    return true;
}

std::size_t History::depth() const {
    return entries.size();
}

bool History::is_empty() const {
    return entries.empty();
}

std::string undo_last(Store &store, History &history) {
    HistoryEntry entry;
    if (!history.pop(entry)) {
        return "ERR EMPTY";
    }
    if (entry.action == "add") {
        if (!store.remove(entry.file_id)) {
            return "ERR NOTFOUND";
        }
    } else {
        if (!entry.has_before || !store.restore(entry.before)) {
            return "ERR CAP";
        }
    }
    return "OK UNDO " + entry.file_id;
}

}  // namespace app
