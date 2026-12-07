#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Template {
    int maxHp;
    int atk;
    int armor;
    i64 credits;
};

Template weaponTemplate(const string& weapon) {
    if (weapon == "rifle") {
        return {100, 18, 6, 60};
    }
    if (weapon == "shotgun") {
        return {90, 24, 4, 55};
    }
    return {80, 30, 2, 50};
}
}  // namespace

Player engine::buildPlayer(i64 id, const string& name,
                           const string& team, const string& weapon) {
    Template spec = weaponTemplate(weapon);
    Player player;
    player.id = id;
    player.name = name;
    player.team = team;
    player.weapon = weapon;
    player.max_hp = spec.maxHp;
    player.hp = spec.maxHp;
    player.atk = spec.atk;
    player.armor = spec.armor;
    player.status = ALIVE;
    player.score = 0;
    player.kills = 0;
    player.credits = spec.credits;
    return player;
}

bool engine::isAlive(const Player& player) {
    return player.status == ALIVE;
}

void engine::markDowned(Player& player) {
    player.hp = 0;
    player.status = DOWN;
}
