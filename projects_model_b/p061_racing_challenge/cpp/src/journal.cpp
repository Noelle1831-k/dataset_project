#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const vector<Racer>& racers, i64 tick) {
    Frame frame;
    frame.racers = racers;
    frame.tick = tick;
    frames_.push_back(frame);
}

size_t Journal::size() const {
    return frames_.size();
}

Frame Journal::restore(size_t steps) {
    if (steps == 0 || steps > frames_.size()) {
        throw ProtocolError(Status::Range);
    }
    size_t index = frames_.size() - steps;
    Frame selected = frames_[index];
    frames_.erase(frames_.begin() + static_cast<long>(index), frames_.end());
    return selected;
}

void Journal::clear() {
    frames_.clear();
}
