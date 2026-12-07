#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::capture(const Registry &registry) {
    history_.push_back(registry);
}

int Journal::size() const {
    return static_cast<int>(history_.size());
}

bool Journal::rollback(Registry &registry, i64 count) {
    if (count < 0 || count > static_cast<i64>(history_.size())) {
        return false;
    }
    size_t target = history_.size() - static_cast<size_t>(count);
    if (count > 0) {
        registry.restore(history_[target].snapshot());
        history_.resize(target);
    }
    return true;
}
