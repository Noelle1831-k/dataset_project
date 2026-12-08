#include "common.hpp"

using namespace std;

namespace engine {

Journal::Journal(Registry &registry) : registry_(registry) {}

void Journal::record() {
    snapshots_.push_back(registry_);
    if (snapshots_.size() > 1000) {
        snapshots_.pop_front();
    }
}

i64 Journal::rollback(i64 steps) {
    i64 applied = 0;
    while (applied < steps && !snapshots_.empty()) {
        registry_ = snapshots_.back();
        snapshots_.pop_back();
        applied += 1;
    }
    return applied;
}

size_t Journal::depth() const {
    return snapshots_.size();
}

}  // namespace engine
