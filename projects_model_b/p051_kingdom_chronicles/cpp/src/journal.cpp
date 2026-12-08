#include "common.hpp"

using namespace std;

namespace engine {

namespace {
constexpr size_t MAX_ENTRIES = 2048;
}

void Journal::capture(const string &kid, const Kingdom *before, const string &kind, i64 turn) {
    if (entries_.size() >= MAX_ENTRIES) {
        entries_.pop_front();
    }
    JournalEntry entry;
    entry.kid = kid;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entry.kind = kind;
    entry.turn = turn;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

pair<i64, i64> Journal::rollback(Registry &registry, i64 steps) {
    if (steps <= 0) {
        throw EngineError("RANGE");
    }
    if (entries_.empty()) {
        throw EngineError("EMPTY");
    }
    i64 take = min(steps, static_cast<i64>(entries_.size()));
    i64 restored = 0;
    i64 turn = registry.turn;
    for (i64 index = 0; index < take; index += 1) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "FOUND") {
            registry.remove(entry.kid);
        } else {
            registry.restore(entry.kid, entry.before);
        }
        turn = entry.turn;
        restored += 1;
    }
    registry.turn = turn;
    return make_pair(restored, turn);
}

}  // namespace engine
