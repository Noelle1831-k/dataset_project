#include "common.hpp"
using namespace std;

namespace engine {
void Journal::remember(const Registry& registry, const string& label) {
    snapshots_.push_back(registry.snapshot());
    labels_.push_back(label);
}

bool Journal::rollback(Registry& registry, size_t& remaining) {
    if (snapshots_.empty()) return false;
    vector<Source> saved = snapshots_.back();
    snapshots_.pop_back();
    if (!labels_.empty()) labels_.pop_back();
    registry.restore(saved);
    remaining = snapshots_.size();
    return true;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
}
