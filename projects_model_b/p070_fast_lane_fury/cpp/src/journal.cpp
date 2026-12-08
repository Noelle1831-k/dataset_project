#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string& event, const string& ident, const Registry& registry) {
    events_.push_back(make_pair(event, ident));
    snapshots_.push_back(registry.snapshot());
}

bool Journal::rollback(int steps, Snapshot& restored) {
    if (steps < 1 || steps > static_cast<int>(snapshots_.size())) return false;
    for (int count = 0; count < steps; ++count) {
        restored = snapshots_.back();
        snapshots_.pop_back();
        events_.pop_back();
    }
    return true;
}

int Journal::event_count() const {
    return static_cast<int>(events_.size());
}

pair<string, string> Journal::last_event() const {
    return events_.empty() ? make_pair(string(), string()) : events_.back();
}
