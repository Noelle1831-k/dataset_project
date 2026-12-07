#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::capture(const Registry& registry) {
    snapshots_.push_back(registry.snapshot());
}

std::size_t JournalLog::depth() const {
    return snapshots_.size();
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(depth())) {
        fail(Status::Range);
    }
    for (i64 index = 0; index < steps; ++index) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
    }
    return steps;
}

void JournalLog::clear() {
    snapshots_.clear();
}

}  // namespace engine
