#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &label, const Registry &registry) {
    if (frames_.size() >= limit_) {
        frames_.erase(frames_.begin());
        labels_.erase(labels_.begin());
    }
    frames_.push_back(registry.snapshot());
    labels_.push_back(label);
}

bool Journal::rewind(Registry &registry, size_t steps) {
    if (steps > frames_.size()) {
        return false;
    }
    vector<ImageRecord> target;
    for (size_t i = 0; i < steps; i += 1) {
        target = frames_.back();
        frames_.pop_back();
        labels_.pop_back();
    }
    if (steps > 0) {
        registry.restore(target);
    }
    return true;
}

size_t Journal::size() const {
    return frames_.size();
}
