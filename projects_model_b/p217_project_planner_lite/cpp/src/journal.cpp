#include "common.hpp"

namespace engine {

void Journal::push(const Registry &registry, i64 tick) {
    Snapshot snap;
    snap.tick = tick;
    snap.tasks = registry.snapshot();
    entries_.push_back(std::move(snap));
    while (static_cast<int>(entries_.size()) > MAX_JOURNAL) {
        entries_.pop_front();
    }
}

int Journal::size() const {
    return static_cast<int>(entries_.size());
}

bool Journal::rollback(Registry &registry, i64 count, i64 &restored, i64 &tick) {
    restored = 0;
    tick = 0;
    while (restored < count && !entries_.empty()) {
        Snapshot snap = std::move(entries_.back());
        entries_.pop_back();
        registry.restore(snap.tasks);
        tick = snap.tick;
        restored += 1;
    }
    return restored > 0;
}

}  // namespace engine
