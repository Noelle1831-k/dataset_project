#include "common.hpp"

#include <algorithm>
#include <string>

namespace engine {

void OperationEngine::save() {
    journal.push(registry.snapshot(), counters);
}

OperationResult OperationEngine::init(const std::string& new_mode,
                                      int new_limit) {
    mode = new_mode;
    limit = new_mode == "duel" ? 2 : new_limit;
    registry = Registry{};
    journal = JournalLog{};
    counters = Counters{};
    return {true, "OK INIT mode=" + mode + " limit=" + std::to_string(limit)};
}

OperationResult OperationEngine::register_player(const std::string& pid,
                                                 const std::string& hero,
                                                 const std::string& team,
                                                 int attack, int defense) {
    if (static_cast<int>(registry.players.size()) >= limit) {
        return {false, "ERR ARENA_FULL"};
    }
    if (registry.find(pid) != nullptr) {
        return {false, "ERR DUPLICATE"};
    }

    save();
    Player player = build_player(pid, hero, team, attack, defense);
    registry.add(player);
    ++counters.total_registered;
    journal.record("REGISTER id=" + pid);
    return {true, "OK REGISTER id=" + pid + " hp=" +
                      std::to_string(player.max_hp)};
}

OperationResult OperationEngine::strike(const std::string& attacker,
                                        const std::string& target,
                                        int power) {
    Player* source = registry.find(attacker);
    Player* victim = registry.find(target);
    if (source == nullptr || victim == nullptr) {
        return {false, "ERR NOT_FOUND"};
    }
    if (source->pid == victim->pid) {
        return {false, "ERR SELF_TARGET"};
    }
    if (source->status != Status::Active) {
        return {false, "ERR ATTACKER_DOWN"};
    }
    if (victim->status != Status::Active) {
        return {false, "ERR TARGET_DOWN"};
    }
    if (source->team == victim->team) {
        return {false, "ERR FRIENDLY_FIRE"};
    }

    save();
    const int raw = source->attack + power - victim->defense;
    const int damage = std::min(kMaxDamage, std::max(1, raw));
    victim->hp = std::max(0, victim->hp - damage);
    source->damage += damage;
    ++counters.total_strikes;
    counters.total_damage += damage;

    if (victim->hp == 0) {
        victim->status = Status::Down;
        ++source->wins;
        ++victim->losses;
        ++counters.knockouts;
    }

    journal.record("STRIKE " + attacker + ">" + target);
    const std::string status =
        victim->status == Status::Active ? "ACTIVE" : "DOWN";
    return {true, "OK STRIKE attacker=" + attacker + " target=" + target +
                      " damage=" + std::to_string(damage) + " hp=" +
                      std::to_string(victim->hp) + " status=" + status};
}

OperationResult OperationEngine::remove_player(const std::string& pid) {
    if (registry.find(pid) == nullptr) {
        return {false, "ERR NOT_FOUND"};
    }

    save();
    registry.remove(pid);
    ++counters.total_removed;
    journal.record("REMOVE id=" + pid);
    return {true, "OK REMOVE id=" + pid + " roster=" +
                      std::to_string(registry.players.size())};
}

OperationResult OperationEngine::rollback(int steps) {
    std::optional<Snapshot> snapshot = journal.rewind(steps);
    if (!snapshot.has_value()) {
        return {false, "ERR ROLLBACK_RANGE"};
    }

    registry.restore(snapshot->players);
    counters = snapshot->counters;
    return {true, "OK ROLLBACK steps=" + std::to_string(steps) + " roster=" +
                      std::to_string(registry.players.size()) + " journal=" +
                      std::to_string(journal.history_size())};
}

}  // namespace engine
