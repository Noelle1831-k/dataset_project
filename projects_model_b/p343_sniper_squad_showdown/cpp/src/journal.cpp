#include "common.hpp"

namespace engine {

void JournalLog::record(const std::string &command, const std::string &arg) {
    seq_ += 1;
    Entry entry;
    entry.seq = seq_;
    entry.command = command;
    entry.arg = arg;
    entries_.push_back(entry);
    while (entries_.size() > JOURNAL_CAP) {
        entries_.pop_front();
    }
}

std::vector<Entry> JournalLog::tail(i64 steps) const {
    std::vector<Entry> result;
    if (steps > MAX_STEPS) {
        steps = MAX_STEPS;
    }
    if (steps <= 0 || entries_.empty()) {
        return result;
    }
    const size_t wanted = static_cast<size_t>(steps);
    if (wanted >= entries_.size()) {
        for (const Entry &entry : entries_) {
            result.push_back(entry);
        }
        return result;
    }
    const size_t begin = entries_.size() - wanted;
    for (size_t index = begin; index < entries_.size(); ++index) {
        result.push_back(entries_[index]);
    }
    return result;
}

size_t JournalLog::size() const {
    return entries_.size();
}

}  // namespace engine
