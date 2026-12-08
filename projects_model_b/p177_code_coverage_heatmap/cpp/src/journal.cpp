#include "common.hpp"

using namespace std;
using namespace engine;

bool JournalLog::record(const string &action, const string &file_id,
                        optional<FileRecord> before) {
    if (entries_.size() >= 10000) {
        return false;
    }
    entries_.push_back(Entry{action, file_id, before});
    return true;
}

size_t JournalLog::depth() const {
    return entries_.size();
}

size_t JournalLog::undo(Registry &registry, size_t count) {
    size_t reverted = 0;
    while (reverted < count && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.action == "REGISTER") {
            registry.remove(entry.file_id);
        } else if (entry.before.has_value()) {
            registry.update(*entry.before);
        }
        ++reverted;
    }
    return reverted;
}

optional<string> JournalLog::last_action() const {
    if (entries_.empty()) {
        return nullopt;
    }
    return entries_.back().action;
}

void JournalLog::clear() {
    entries_.clear();
}
