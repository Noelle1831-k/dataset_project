#include "common.hpp"
using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::record(const string& action, const string& song_id, const Song* before) {
    Change change;
    change.action = action;
    change.song_id = song_id;
    change.has_before = before != nullptr;
    if (before != nullptr) change.before = *before;
    changes_.push_back(change);
    while (changes_.size() > capacity_) changes_.pop_front();
}

size_t JournalLog::remaining() const {
    return changes_.size();
}

int JournalLog::replay(Registry& registry, int steps) {
    if (steps < 1 || static_cast<size_t>(steps) > changes_.size()) {
        throw EngineError("ROLLBACK_RANGE");
    }
    int reverted = 0;
    while (reverted < steps) {
        Change change = changes_.back();
        changes_.pop_back();
        if (change.action == "REGISTER") {
            Song discarded;
            registry.erase(change.song_id, discarded);
        } else if (change.action == "REMOVE" || change.action == "UPDATE") {
            if (!change.has_before) throw EngineError("JOURNAL_CORRUPT");
            registry.put(change.before);
        } else {
            throw EngineError("JOURNAL_CORRUPT");
        }
        ++reverted;
    }
    return reverted;
}
