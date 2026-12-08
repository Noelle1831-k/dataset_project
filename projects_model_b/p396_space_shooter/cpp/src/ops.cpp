#include "common.hpp"

namespace engine {
namespace {
std::string lower_copy(const std::string& text) {
    std::string copy = text;
    for (char& ch : copy) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return copy;
}
}  // namespace

std::vector<std::string> Engine::init(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"power", "hull", "shield"});
    if (!bad.empty()) return {"ERR " + bad};
    i64 power = 0, hull = 0, shield = 0;
    if (!decode_int(fields.at("power"), power) || !decode_int(fields.at("hull"), hull) ||
        !decode_int(fields.at("shield"), shield)) {
        return {"ERR TYPE"};
    }
    if (power < 1 || power > 100 || hull < 1 || hull > 100 || shield < 0 || shield > 100) {
        return {"ERR RANGE"};
    }
    journal.clear();
    reg.reset(build_ship(power, hull, shield));
    return {"OK INIT power=" + std::to_string(power) + " hull=" + std::to_string(hull) +
            " shield=" + std::to_string(shield) + " fuel=100"};
}

std::vector<std::string> Engine::spawn(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"id", "type", "x", "y", "hp"});
    if (!bad.empty()) return {"ERR " + bad};
    std::string ident;
    i64 x = 0, y = 0, hp = 0;
    const bool numeric = decode_int(fields.at("x"), x) && decode_int(fields.at("y"), y) &&
                         decode_int(fields.at("hp"), hp);
    const std::string kind = lower_copy(fields.at("type"));
    if (!decode_word(fields.at("id"), ident) || !numeric || !valid_kind(kind)) {
        return {"ERR TYPE"};
    }
    if (x < 0 || x > 1000 || y < 0 || y > 1000 || hp < 1 || hp > 500) {
        return {"ERR RANGE"};
    }
    if (reg.lookup(ident) != nullptr) return {"ERR EXISTS"};
    journal.record(reg.snapshot());
    reg.add(build_enemy(ident, kind, x, y, hp));
    return {"OK SPAWN id=" + ident + " type=" + kind +
            " active=" + std::to_string(reg.active_enemies().size())};
}

std::vector<std::string> Engine::fire(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"id", "damage"});
    if (!bad.empty()) return {"ERR " + bad};
    std::string ident;
    i64 damage = 0;
    if (!decode_word(fields.at("id"), ident) || !decode_int(fields.at("damage"), damage)) {
        return {"ERR TYPE"};
    }
    if (damage < 1 || damage > 100) return {"ERR RANGE"};
    Enemy *enemy = reg.lookup(ident);
    if (enemy == nullptr) return {"ERR NOT_FOUND"};
    if (enemy->status != "active") return {"ERR EMPTY"};
    if (damage > reg.ship.power) return {"ERR POWER"};
    journal.record(reg.snapshot());
    enemy->hp = std::max<i64>(0, enemy->hp - damage);
    std::string outcome = "active";
    if (enemy->hp == 0) {
        enemy->status = "destroyed";
        const std::pair<i64, i64> reward = kill_reward(*enemy);
        reg.ship.score += reward.first;
        reg.ship.credits += reward.second;
        reg.ship.kills += 1;
        outcome = "destroyed";
    }
    return {"OK FIRE id=" + ident + " damage=" + std::to_string(damage) +
            " hp=" + std::to_string(enemy->hp) + " status=" + outcome};
}

std::vector<std::string> Engine::move(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"dx", "dy"});
    if (!bad.empty()) return {"ERR " + bad};
    i64 dx = 0, dy = 0;
    if (!decode_int(fields.at("dx"), dx) || !decode_int(fields.at("dy"), dy)) {
        return {"ERR TYPE"};
    }
    if (dx < -100 || dx > 100 || dy < -100 || dy > 100) return {"ERR RANGE"};
    const i64 nx = reg.ship.x + dx;
    const i64 ny = reg.ship.y + dy;
    if (nx < 0 || nx > 1000 || ny < 0 || ny > 1000) return {"ERR BOUNDS"};
    const i64 cost = (std::abs(dx) + std::abs(dy) + 9) / 10;
    if (cost > reg.ship.fuel) return {"ERR FUEL"};
    journal.record(reg.snapshot());
    reg.ship.x = nx;
    reg.ship.y = ny;
    reg.ship.fuel -= cost;
    return {"OK MOVE x=" + std::to_string(nx) + " y=" + std::to_string(ny) +
            " fuel=" + std::to_string(reg.ship.fuel) + " cost=" + std::to_string(cost)};
}

std::vector<std::string> Engine::upgrade(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"stat", "amount"});
    if (!bad.empty()) return {"ERR " + bad};
    const std::string stat = lower_copy(fields.at("stat"));
    i64 amount = 0;
    if (!decode_int(fields.at("amount"), amount) ||
        (stat != "power" && stat != "hull" && stat != "shield")) {
        return {"ERR TYPE"};
    }
    if (amount < 1 || amount > 10) return {"ERR RANGE"};
    i64& current = stat == "power" ? reg.ship.power : stat == "hull" ? reg.ship.hull
                                                                         : reg.ship.shield;
    if (current + amount > 100) return {"ERR CAP"};
    const i64 cost = amount * 8;
    if (reg.ship.credits < cost) return {"ERR CREDITS"};
    journal.record(reg.snapshot());
    current += amount;
    reg.ship.credits -= cost;
    return {"OK UPGRADE stat=" + stat + " value=" + std::to_string(current) +
            " cost=" + std::to_string(cost) + " credits=" + std::to_string(reg.ship.credits)};
}

std::vector<std::string> Engine::rollback(const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"steps"});
    if (!bad.empty()) return {"ERR " + bad};
    i64 steps = 0;
    if (!decode_int(fields.at("steps"), steps)) return {"ERR TYPE"};
    if (steps < 1 || steps > 20) return {"ERR RANGE"};
    if (!journal.rollback(reg, steps)) return {"ERR EMPTY"};
    return {"OK ROLLBACK steps=" + std::to_string(steps)};
}
}  // namespace engine
