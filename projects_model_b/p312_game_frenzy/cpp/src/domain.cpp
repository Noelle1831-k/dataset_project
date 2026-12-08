#include "common.hpp"

#include <map>

namespace engine {
namespace {

struct BaseStats {
    i64 hp;
    i64 atk;
    i64 defense;
};

const std::map<std::string, BaseStats>& role_table() {
    static const std::map<std::string, BaseStats> table = {
        {"STRIKER", {100, 14, 4}},
        {"GUARDIAN", {120, 10, 7}},
        {"RAVAGER", {90, 16, 3}},
    };
    return table;
}

const std::map<std::string, BaseStats>& gear_table() {
    static const std::map<std::string, BaseStats> table = {
        {"BLADE", {0, 6, 0}},
        {"AEGIS", {0, 0, 4}},
        {"CORE", {20, 0, 0}},
        {"AMP", {0, 2, 2}},
    };
    return table;
}

}  // namespace

bool role_exists(const std::string& role) {
    return role_table().count(role) != 0;
}

bool gear_exists(const std::string& item) {
    return gear_table().count(item) != 0;
}

bool build_player(const std::string& pid, const std::string& role,
                  Player& player, std::string& error) {
    auto found = role_table().find(role);
    if (found == role_table().end()) {
        error = "UNKNOWN_ROLE";
        return false;
    }
    const BaseStats& base = found->second;
    player = Player{};
    player.pid = pid;
    player.role = role;
    player.item = "-";
    player.base_hp = base.hp;
    player.max_hp = base.hp;
    player.hp = base.hp;
    player.atk = base.atk;
    player.defense = base.defense;
    return true;
}

bool apply_gear(Player& player, const std::string& item, std::string& error) {
    auto bonus = gear_table().find(item);
    auto base = role_table().find(player.role);
    if (bonus == gear_table().end() || base == role_table().end()) {
        error = "UNKNOWN_ITEM";
        return false;
    }
    player.max_hp = base->second.hp + bonus->second.hp;
    player.atk = base->second.atk + bonus->second.atk;
    player.defense = base->second.defense + bonus->second.defense;
    player.item = item;
    if (player.hp > player.max_hp) {
        player.hp = player.max_hp;
    }
    return true;
}

bool is_alive(const Player& player) {
    return player.hp > 0;
}

i64 strike_damage(const Player& attacker, const Player& target) {
    i64 damage = attacker.atk - target.defense;
    if (damage < 1) {
        damage = 1;
    }
    if (attacker.role == "STRIKER") {
        damage += 2;
    }
    if (attacker.hp * 2 <= attacker.max_hp) {
        damage += 3;
    }
    return damage;
}

}  // namespace engine
