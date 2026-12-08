#include "common.hpp"

namespace engine {

void Journal::push(const Snapshot &snapshot) {
    records_.push_back(snapshot);
}

size_t Journal::depth() const {
    return records_.size();
}

bool Journal::rollback(size_t steps, size_t &applied, Snapshot &restored) {
    applied = std::min(steps, records_.size());
    if (applied == 0) {
        return false;
    }
    for (size_t index = 0; index < applied; ++index) {
        restored = records_.back();
        records_.pop_back();
    }
    return true;
}

void Journal::clear() {
    records_.clear();
}

}  // namespace engine
