#include "common.hpp"

namespace engine {
Ship build_ship(i64 power, i64 hull, i64 shield) {
    Ship ship;
    ship.x = 500;
    ship.y = 500;
    ship.power = power;
    ship.hull = hull;
    ship.shield = shield;
    ship.fuel = 100;
    return ship;
}

Enemy build_enemy(const std::string& ident, const std::string& kind,
                  i64 x, i64 y, i64 hp) {
    Enemy enemy;
    enemy.ident = ident;
    enemy.kind = kind;
    enemy.x = x;
    enemy.y = y;
    enemy.hp = hp;
    enemy.max_hp = hp;
    enemy.status = "active";
    return enemy;
}

bool valid_kind(const std::string& kind) {
    return kind == "scout" || kind == "fighter" || kind == "boss";
}

bool valid_status(const std::string& status) {
    return status == "active" || status == "destroyed";
}

std::pair<i64, i64> kill_reward(const Enemy& enemy) {
    i64 base = 100;
    if (enemy.kind == "fighter") base = 250;
    if (enemy.kind == "boss") base = 1000;
    return {base + enemy.max_hp * 2, base / 10};
}
}  // namespace engine
