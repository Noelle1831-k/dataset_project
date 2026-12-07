#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &kind, const string &team,
                        const Match *match, i64 weight) {
    Entry entry;
    seq_ += 1;
    entry.seq = seq_;
    entry.kind = kind;
    entry.team = team;
    entry.mode = match == NULL ? string() : match->mode;
    entry.tick = match == NULL ? 0 : match->tick;
    entry.weight = weight;
    entries_.push_back(entry);
}

void JournalLog::push(const Snapshot &snap, const string &kind) {
    stack_.push_back(make_pair(kind, snap));
}

bool JournalLog::pop(Snapshot &out) {
    if (stack_.empty()) {
        return false;
    }
    out = stack_.back().second;
    stack_.pop_back();
    return true;
}

size_t JournalLog::depth() const {
    return stack_.size();
}

size_t JournalLog::size() const {
    return entries_.size();
}

const vector<JournalLog::Entry> &JournalLog::entries() const {
    return entries_;
}
