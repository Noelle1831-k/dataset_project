#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string& sid, const PitchSnapshot& snapshot) {
    histories[sid].push_back(snapshot);
    ++records;
}

size_t Journal::depth(const string& sid) const {
    auto it = histories.find(sid);
    return it == histories.end() ? 0 : it->second.size();
}

bool Journal::rollback(Scale& scale, int& count) {
    auto it = histories.find(scale.sid);
    if (it == histories.end() || it->second.empty()) {
        return false;
    }
    PitchSnapshot snapshot = it->second.back();
    it->second.pop_back();
    dom_restore(scale, snapshot);
    ++replays;
    count = static_cast<int>(scale.pitches.size());
    return true;
}

void Journal::discard(const string& sid) {
    auto it = histories.find(sid);
    if (it != histories.end()) {
        it->second.clear();
    }
}

size_t Journal::total_frames() const {
    size_t total = 0;
    for (const auto& entry : histories) {
        total += entry.second.size();
    }
    return total;
}
