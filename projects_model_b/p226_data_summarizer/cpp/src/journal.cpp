#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t kMaxHistory = 600;
}

void Journal::capture(const Registry& registry) {
    if (snapshots_.size() >= kMaxHistory) throw ProtocolError{Status::Capacity};
    snapshots_.push_back(registry.snapshot());
}

int Journal::rollback(Registry& registry, int steps) {
    int restored = 0;
    while (restored < steps && !snapshots_.empty()) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
        ++restored;
    }
    return restored;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
