#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &label, const Snapshot &snapshot) {
    entries_.push_back({label, snapshot});
}

bool Journal::empty() const {
    return entries_.empty();
}

size_t Journal::size() const {
    return entries_.size();
}

vector<string> Journal::labels() const {
    vector<string> result;
    for (const auto &entry : entries_) result.push_back(entry.first);
    return result;
}

size_t Journal::rollback(size_t steps, const function<void(const Snapshot &)> &restore) {
    size_t applied = 0;
    while (applied < steps) {
        if (entries_.empty()) break;
        auto entry = entries_.back();
        entries_.pop_back();
        restore(entry.second);
        ++applied;
    }
    return applied;
}
