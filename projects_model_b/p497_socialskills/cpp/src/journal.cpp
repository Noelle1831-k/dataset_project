#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry& registry) {
    frames.push_back(registry.snapshot());
    if (static_cast<i64>(frames.size()) > limit) frames.erase(frames.begin());
}

size_t Journal::depth() const {
    return frames.size();
}

RollResult Journal::rollback(Registry& registry, i64 requested) {
    if (requested <= 0 || frames.empty()) {
        return RollResult{0, static_cast<i64>(frames.size())};
    }
    i64 applied = min<i64>(requested, static_cast<i64>(frames.size()));
    i64 keep = static_cast<i64>(frames.size()) - applied;
    registry.restore(frames[static_cast<size_t>(keep)]);
    frames.erase(frames.begin() + keep, frames.end());
    return RollResult{applied, static_cast<i64>(frames.size())};
}
