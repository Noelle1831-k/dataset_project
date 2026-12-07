#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

int Journal::depth() const {
    return static_cast<int>(snapshots_.size());
}

bool Journal::rollback(Registry &registry, i64 count, string &error) {
    if (count < 1 || count > static_cast<i64>(snapshots_.size())) {
        error = "RANGE";
        return false;
    }
    size_t keep = snapshots_.size() - static_cast<size_t>(count);
    registry.restore(snapshots_[keep]);
    snapshots_.resize(keep);
    return true;
}

}  // namespace engine
