#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &label, const vector<Racer> &before) {
    frames_.push_back({label, before});
    if (frames_.size() > 64) {
        frames_.erase(frames_.begin());
    }
}

int Journal::size() const {
    return static_cast<int>(frames_.size());
}

int Journal::rollback(Registry &registry, int steps) {
    int total = size();
    if (total == 0) return -1;
    if (steps < 1 || steps > total) return -1;
    vector<Racer> target = frames_[static_cast<size_t>(total - steps)].before;
    for (int count = 0; count < steps; ++count) frames_.pop_back();
    registry.restore(target);
    return registry.count();
}
