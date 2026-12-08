#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(JournalKind kind, const Snippet &snapshot) {
    entries_.push_back(JournalEntry{kind, snapshot});
    if (entries_.size() > limit_) {
        entries_.pop_front();
    }
}

size_t JournalLog::size() const {
    return entries_.size();
}

bool JournalLog::can_rollback(int steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= entries_.size();
}

int JournalLog::rollback(Registry &registry, int steps) {
    if (!can_rollback(steps)) {
        throw CommandError(Status::Empty);
    }
    int applied = steps;
    while (steps > 0) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == JournalKind::Register) {
            registry.remove(entry.old.id);
        } else if (entry.kind == JournalKind::Update) {
            registry.replace(entry.old);
        } else {
            registry.restore(entry.old);
        }
        steps -= 1;
    }
    return applied;
}
