#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() { frames.clear(); }

void Journal::record(i64 tick, const Registry &registry) {
    if (frames.size() >= limit) frames.pop_front();
    Snapshot frame;
    frame.tick = tick;
    frame.units = registry.capture().units;
    frames.push_back(std::move(frame));
}

bool Journal::empty() const {
    return frames.empty();
}

bool Journal::undo(Snapshot &out) {
    if (frames.empty()) return false;
    out = std::move(frames.back());
    frames.pop_back();
    return true;
}

size_t Journal::depth() const { return frames.size(); }
