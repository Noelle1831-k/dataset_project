#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const string &op, const State &state) {
    if (entries_.size() >= limit_) {
        entries_.pop_front();
    }
    entries_.emplace_back(op, cloneState(state));
}

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::rollback(string &op, State &snapshot) {
    if (entries_.empty()) {
        return false;
    }
    op = entries_.back().first;
    snapshot = entries_.back().second;
    entries_.pop_back();
    snapshot.undos += 1;
    return true;
}

vector<string> JournalLog::replayLabels() const {
    vector<string> labels;
    for (const auto &entry : entries_) {
        labels.push_back(entry.first);
    }
    return labels;
}

}  // namespace engine
