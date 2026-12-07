#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::commit(const Registry &registry) {
    states.push_back(registry.clone());
}

i64 Journal::depth() const {
    if (states.empty()) return 0;
    return static_cast<i64>(states.size()) - 1;
}

bool Journal::rollback(Registry &registry, i64 steps, i64 &remaining) {
    if (states.empty()) return false;
    if (steps < 1) return false;
    if (steps > depth()) return false;
    i64 target = static_cast<i64>(states.size()) - 1 - steps;
    registry.items = states[static_cast<size_t>(target)].clone().items;
    while (static_cast<i64>(states.size()) > target + 1) states.pop_back();
    remaining = target;
    return true;
}
