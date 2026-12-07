#include "common.hpp"
using namespace std;
using namespace engine;

static bool valid_step_count(size_t depth, i64 steps) {
    if (steps < 1 || steps > 50) return false;
    return depth > 0 && static_cast<size_t>(steps) <= depth;
}

static void replay_one(Registry& registry, RegistryState& frame) {
    registry.restore(frame);
}

void Journal::record(const Registry& registry) {
    frames_.push_back(registry.snapshot());
    transactions_ += 1;
}

string Journal::rollback(Registry& registry, i64 steps) {
    if (steps < 1 || steps > 50) return "ERR RANGE";
    if (!valid_step_count(frames_.size(), steps)) return "ERR EMPTY";
    for (i64 index = 0; index < steps; ++index) {
        replay_one(registry, frames_.back());
        frames_.pop_back();
    }
    return "OK ROLLBACK steps=" + to_string(steps);
}
