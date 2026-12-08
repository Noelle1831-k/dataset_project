#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &job_id, const Snapshot &before, const string &action) {
    entries_.push_back(Entry{job_id, before, action});
}

i64 JournalLog::count_for(const string &job_id) const {
    i64 total = 0;
    for (const Entry &entry : entries_) {
        if (entry.job_id == job_id) {
            total += 1;
        }
    }
    return total;
}

bool JournalLog::take(const string &job_id, i64 steps, Snapshot &before) {
    vector<size_t> indexes;
    for (size_t index = 0; index < entries_.size(); ++index) {
        if (entries_[index].job_id == job_id) {
            indexes.push_back(index);
        }
    }
    if (indexes.size() < static_cast<size_t>(steps)) {
        return false;
    }
    const size_t start = indexes.size() - static_cast<size_t>(steps);
    before = entries_[indexes[start]].before;
    for (size_t cursor = indexes.size(); cursor-- > start;) {
        entries_.erase(entries_.begin() + static_cast<long>(indexes[cursor]));
    }
    return true;
}

vector<string> JournalLog::actions_for(const string &job_id) const {
    vector<string> actions;
    for (const Entry &entry : entries_) {
        if (entry.job_id == job_id) {
            actions.push_back(entry.action);
        }
    }
    return actions;
}
