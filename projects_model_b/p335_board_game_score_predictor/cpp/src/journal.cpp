#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record_register(const string &player_id) {
    UndoEntry entry;
    entry.kind = UndoKind::Register;
    entry.player_id = player_id;
    entries_.push_back(entry);
}

void Journal::record_score(const string &player_id, const string &game_code,
                           i64 score, i64 matches, i64 total, i64 best, i64 last) {
    UndoEntry entry;
    entry.kind = UndoKind::Record;
    entry.player_id = player_id;
    entry.game_code = game_code;
    entry.score = score;
    entry.matches = matches;
    entry.total = total;
    entry.best = best;
    entry.last = last;
    entries_.push_back(entry);
}

size_t Journal::remaining() const {
    return entries_.size();
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return -1;
    }
    for (i64 index = 0; index < steps; ++index) {
        UndoEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == UndoKind::Record) {
            Player *player = registry.find(entry.player_id);
            if (player == nullptr) {
                return -1;
            }
            player->matches = entry.matches;
            player->total = entry.total;
            player->best = entry.best;
            player->last = entry.last;
            registry.pop_score(entry.game_code);
        } else if (!registry.remove(entry.player_id)) {
            return -1;
        }
    }
    return static_cast<i64>(entries_.size());
}

bool engine::replay_depth(const Journal &journal, i64 requested) {
    return requested >= 1 && static_cast<size_t>(requested) <= journal.remaining();
}
