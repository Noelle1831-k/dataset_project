#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::ensure(const string &project_id) {
    if (histories_.find(project_id) == histories_.end()) {
        histories_[project_id] = vector<vector<pair<string, i64>>>();
    }
}

int JournalLog::push(const string &project_id,
                     const vector<pair<string, i64>> &pairs) {
    ensure(project_id);
    histories_[project_id].push_back(pairs);
    pushes_ += 1;
    return static_cast<int>(histories_[project_id].size());
}

int JournalLog::depth(const string &project_id) const {
    auto found = histories_.find(project_id);
    if (found == histories_.end()) {
        return 0;
    }
    return static_cast<int>(found->second.size());
}

bool JournalLog::rewind(const string &project_id, i64 steps,
                        vector<pair<string, i64>> &target, int &remaining) {
    ensure(project_id);
    auto &history = histories_[project_id];
    if (steps <= 0) {
        remaining = static_cast<int>(history.size());
        return false;
    }
    if (steps >= static_cast<i64>(history.size())) {
        history.clear();
        target.clear();
        remaining = 0;
        return true;
    }
    for (i64 index = 0; index < steps; ++index) {
        target = history.back();
        history.pop_back();
    }
    remaining = static_cast<int>(history.size());
    return true;
}

void JournalLog::clear(const string &project_id) {
    histories_[project_id].clear();
}
