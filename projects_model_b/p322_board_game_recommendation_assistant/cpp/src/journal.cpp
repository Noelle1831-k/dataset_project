#include "common.hpp"

using namespace std;

namespace engine {
static const size_t HISTORY_LIMIT = 512;

size_t JournalLog::available() const { return entries_.size(); }

void JournalLog::capture(const vector<Game>& games, bool has_pref, const Preferences& pref) {
    Snapshot shot;
    shot.games = games;
    shot.has_pref = has_pref;
    shot.pref = pref;
    entries_.push_back(shot);
    if (entries_.size() > HISTORY_LIMIT) entries_.erase(entries_.begin());
}

RollbackResult JournalLog::rollback(i64 steps, GameRegistry& registry) {
    size_t count = entries_.size();
    if (count == 0) throw ProtocolError{"EMPTY_HISTORY", ""};
    if (steps < 1 || static_cast<size_t>(steps) > count) {
        throw ProtocolError{"RANGE", "steps=" + to_string(steps) + " available=" + to_string(count)};
    }
    size_t index = count - static_cast<size_t>(steps);
    const Snapshot& target = entries_[index];
    registry.restore(target.games);
    RollbackResult result;
    result.remaining = index;
    result.has_pref = target.has_pref;
    result.pref = target.pref;
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    return result;
}
}
