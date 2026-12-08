#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::checkpoint(const Registry &registry) {
    if (states_.size() >= limit_) states_.pop_front();
    states_.push_back(registry.export_state());
}

size_t Journal::depth() const {
    return states_.size();
}

size_t Journal::rollback(Registry &registry, size_t steps) {
    if (states_.empty()) return 0;
    size_t undone = 0;
    while (undone < steps && !states_.empty()) {
        auto state = states_.back();
        states_.pop_back();
        registry.restore_state(state);
        ++undone;
    }
    return undone;
}
