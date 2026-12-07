#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const string &photo_id, const SnapshotView &snapshot) {
    histories[photo_id].push_back(snapshot);
    pushes += 1;
}

bool Journal::pop(const string &photo_id, SnapshotView &out) {
    auto found = histories.find(photo_id);
    if (found == histories.end() || found->second.empty()) {
        return false;
    }
    out = found->second.back();
    found->second.pop_back();
    pops += 1;
    return true;
}

i64 Journal::depth(const string &photo_id) const {
    auto found = histories.find(photo_id);
    if (found == histories.end()) {
        return 0;
    }
    return static_cast<i64>(found->second.size());
}

i64 Journal::total_depth() const {
    i64 total = 0;
    for (const auto &entry : histories) {
        total += static_cast<i64>(entry.second.size());
    }
    return total;
}

bool Journal::has_history(const string &photo_id) const {
    return depth(photo_id) > 0;
}

void Journal::discard(const string &photo_id) {
    histories.erase(photo_id);
}

i64 Journal::push_total() const {
    return pushes;
}

i64 Journal::pop_total() const {
    return pops;
}
