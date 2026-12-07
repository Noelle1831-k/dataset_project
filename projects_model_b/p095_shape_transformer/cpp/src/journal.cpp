#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal() : snapshots_(1), version_(0) {}

size_t Journal::commit(const Registry &registry) {
    ++version_;
    snapshots_.resize(version_);
    snapshots_.push_back(registry.snapshot());
    return version_;
}

size_t Journal::version() const {
    return version_;
}

bool Journal::canRestore(size_t target) const {
    return target <= version_;
}

bool Journal::restore(Registry &registry, size_t target) {
    if (!canRestore(target)) {
        return false;
    }
    registry.restore(snapshots_[target]);
    version_ = target;
    snapshots_.resize(version_ + 1);
    return true;
}
