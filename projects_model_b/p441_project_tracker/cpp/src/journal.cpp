#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &verb, const string &pid,
                        const vector<Project> &state) {
    Entry entry;
    entry.verb = verb;
    entry.pid = pid;
    entry.state = state;
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

Status JournalLog::rollback(int count, vector<Project> &state) {
    if (count < 1) {
        return Status::BadArg;
    }
    if (static_cast<size_t>(count) > entries_.size()) {
        return Status::Empty;
    }
    size_t anchor = entries_.size() - static_cast<size_t>(count);
    state = entries_[anchor].state;
    while (entries_.size() > anchor) {
        entries_.pop_back();
    }
    return Status::Ok;
}
