#include "common.hpp"
using namespace engine;

void Journal::clear() { frames_.clear(); }
i64 Journal::depth() const { return static_cast<i64>(frames_.size()); }

void Journal::record(const RegistryState &state) {
    frames_.push_back(state);
    if (frames_.size() > 4096) frames_.pop_front();
}

std::optional<RegistryState> Journal::peek(i64 steps) const {
    if (steps < 1 || steps > static_cast<i64>(frames_.size())) return std::nullopt;
    return frames_[frames_.size() - static_cast<size_t>(steps)];
}

i64 Journal::capacity() const { return 4096; }

bool Journal::rewind(i64 steps, RegistryState &out) {
    auto target = peek(steps);
    if (!target) return false;
    out = *target;
    for (i64 count = 0; count < steps; ++count) frames_.pop_back();
    return true;
}
