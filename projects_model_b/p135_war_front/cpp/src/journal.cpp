#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const Registry& registry) {
    history.push_back(registry.snapshot());
    if (history.size() > HISTORY_LIMIT) {
        history.pop_front();
    }
}

bool Journal::rollback(Registry& registry, i64& depth) {
    if (history.empty()) {
        return false;
    }
    Snapshot snap = history.back();
    history.pop_back();
    registry.restore(snap);
    depth = static_cast<i64>(history.size());
    return true;
}

size_t Journal::depth() const {
    return history.size();
}

void Journal::clear() {
    history.clear();
}

}  // namespace engine
