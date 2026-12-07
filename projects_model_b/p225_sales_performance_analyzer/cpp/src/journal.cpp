#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(int capacity) : capacity_(capacity) {}

void JournalLog::init() {
    entries_.clear();
    seq_ = 0;
}

void engine::jrn_init(JournalLog &journal) {
    journal.init();
}

JournalEntry JournalLog::record(const string &kind, const string &target,
                                        const Snapshot &snapshot) {
    seq_ += 1;
    JournalEntry entry;
    entry.seq = seq_;
    entry.kind = kind;
    entry.target = target;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    while (static_cast<int>(entries_.size()) > capacity_) {
        entries_.pop_front();
    }
    return entry;
}

int JournalLog::depth() const {
    return static_cast<int>(entries_.size());
}

int JournalLog::seq() const {
    return entries_.empty() ? 0 : entries_.back().seq;
}

int JournalLog::parse_depth(const Fields &fields) const {
    if (fields.count("n") == 0 || fields.size() != 1) {
        throw Err("ERR BAD_ARG");
    }
    return static_cast<int>(lex_int(fields.at("n"), 1, 50, "n"));
}

RollResult JournalLog::rollback(int steps) {
    if (entries_.empty()) {
        throw Err("ERR EMPTY");
    }
    if (steps > static_cast<int>(entries_.size())) {
        throw Err("ERR BAD_ARG");
    }
    int cut = static_cast<int>(entries_.size()) - steps;
    RollResult result;
    result.snapshot = entries_[cut].snapshot;
    result.undone = steps;
    entries_.erase(entries_.begin() + cut, entries_.end());
    seq_ = entries_.empty() ? 0 : entries_.back().seq;
    result.seq = seq_;
    return result;
}
