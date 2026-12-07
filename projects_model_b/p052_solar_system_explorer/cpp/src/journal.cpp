#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const vector<Mission> &snapshot) {
    history_.push_back(snapshot);
}

size_t Journal::depth() const {
    return history_.size();
}

bool Journal::can_rollback(size_t steps) const {
    return steps <= history_.size();
}

bool Journal::rollback(Registry &registry, size_t steps) {
    if (!can_rollback(steps)) return false;
    for (size_t index = 0; index < steps; ++index) {
        registry.restore(history_.back());
        history_.pop_back();
    }
    return true;
}
