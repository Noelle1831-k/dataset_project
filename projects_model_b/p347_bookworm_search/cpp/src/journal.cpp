#include "common.hpp"

namespace engine {

i64 JournalLog::record(const std::string &op, const std::string &bid, const Book *before) {
    seq_ += 1;
    JournalEntry entry;
    entry.seq = seq_;
    entry.op = op;
    entry.bid = bid;
    entry.hasBefore = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
    return seq_;
}

i64 JournalLog::pending() const {
    return static_cast<i64>(entries_.size());
}

std::pair<i64, std::vector<std::string>> JournalLog::replay(Registry &registry, i64 steps) {
    if (entries_.empty()) {
        throw EngineError(Status::Empty);
    }
    std::vector<std::string> lines;
    i64 applied = 0;
    while (applied < steps && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.op == "REGISTER") {
            if (registry.find(entry.bid) != nullptr) {
                registry.remove(entry.bid);
            }
        } else if (entry.op == "REMOVE") {
            if (entry.hasBefore && registry.find(entry.bid) == nullptr) {
                registry.add(entry.before);
            }
        } else if (entry.op == "UPDATE") {
            if (entry.hasBefore && registry.find(entry.bid) != nullptr) {
                registry.replace(entry.before);
            }
        }
        lines.push_back("UNDO " + std::to_string(entry.seq) + "|" + entry.op + "|" + entry.bid);
        applied += 1;
    }
    return std::make_pair(applied, lines);
}

std::vector<std::string> JournalLog::history(i64 limit) const {
    std::vector<std::string> out;
    i64 count = static_cast<i64>(entries_.size());
    i64 start = count > limit ? count - limit : 0;
    for (i64 i = start; i < count; i += 1) {
        const JournalEntry &entry = entries_[static_cast<std::size_t>(i)];
        out.push_back(std::to_string(entry.seq) + "|" + entry.op + "|" + entry.bid);
    }
    return out;
}

}  // namespace engine
