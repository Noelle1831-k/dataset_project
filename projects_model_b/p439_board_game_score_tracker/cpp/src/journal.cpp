#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record_register(i64 pid) {
    if (entries.size() >= limit) {
        entries.pop_front();
    }
    JournalEntry entry;
    entry.kind = "register";
    entry.pid = pid;
    entries.push_back(entry);
}

void Journal::record_update(i64 pid, i64 score, i64 plays) {
    if (entries.size() >= limit) {
        entries.pop_front();
    }
    JournalEntry entry;
    entry.kind = "update";
    entry.pid = pid;
    entry.score = score;
    entry.plays = plays;
    entries.push_back(entry);
}

void Journal::record_remove(const Player& player) {
    if (entries.size() >= limit) {
        entries.pop_front();
    }
    JournalEntry entry;
    entry.kind = "remove";
    entry.pid = player.pid;
    entry.score = player.score;
    entry.plays = player.plays;
    entry.name = player.name;
    entry.game = player.game;
    entries.push_back(entry);
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

i64 Journal::revert(i64 count, Registry& registry) {
    i64 applied = 0;
    while (applied < count && !entries.empty()) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "register") {
            Player discarded;
            registry.remove(entry.pid, &discarded);
        } else if (entry.kind == "update") {
            Player* player = registry.get(entry.pid);
            if (player != nullptr) {
                player->score = entry.score;
                player->plays = entry.plays;
            }
        } else {
            registry.restore(entry);
        }
        applied += 1;
    }
    registry.rollbacks += applied;
    return applied;
}

}  // namespace engine
