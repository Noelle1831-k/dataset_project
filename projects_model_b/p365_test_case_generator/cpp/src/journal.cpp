#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const vector<Suite> &rows, const string &label) {
    snapshots_.push_back(dom_clone(rows));
    history_.push_back(label);
    while (snapshots_.size() > capacity_) {
        snapshots_.pop_front();
        history_.pop_front();
    }
}

bool JournalLog::empty() const { return snapshots_.empty(); }

size_t JournalLog::depth() const { return snapshots_.size(); }

vector<Suite> JournalLog::rewind(size_t steps, size_t &actual) {
    actual = min(steps, snapshots_.size());
    vector<Suite> restored;
    for (size_t index = 0; index < actual; ++index) {
        restored = snapshots_.back();
        snapshots_.pop_back();
        if (!history_.empty()) history_.pop_back();
    }
    return restored;
}
