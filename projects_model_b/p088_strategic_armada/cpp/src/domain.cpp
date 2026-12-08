#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::class_factor(const string &cls) {
    if (cls == "scout") return 1;
    if (cls == "frigate") return 2;
    if (cls == "cruiser") return 3;
    if (cls == "dread") return 4;
    throw EngineError("ARG");
}

i64 engine::registration_cost(const string &cls, i64 attack, i64 shield, i64 speed) {
    return class_factor(cls) * (attack * 4 + shield * 3 + speed * 2);
}

i64 engine::upgrade_cost(const Ship &ship, const string &stat, i64 delta) {
    i64 rate = stat == "attack" ? 6 : (stat == "shield" ? 5 : 4);
    return class_factor(ship.cls) * delta * rate;
}

i64 engine::upgrade_value(const Ship &ship, const string &stat, i64 delta) {
    i64 current = 0;
    i64 cap = 0;
    if (stat == "attack") { current = ship.attack; cap = 300; }
    else if (stat == "shield") { current = ship.shield; cap = 300; }
    else if (stat == "speed") { current = ship.speed; cap = 80; }
    else throw EngineError("ARG");
    if (current + delta > cap) throw EngineError("LIMIT");
    return current + delta;
}

Ship engine::make_ship(const string &ident, const string &cls, i64 attack, i64 shield, i64 speed) {
    string canonical = parse_identifier(ident);
    if (attack < 0 || attack > 300 || shield < 0 || shield > 300 || speed < 1 || speed > 80) {
        throw EngineError("ARG");
    }
    class_factor(cls);
    Ship ship;
    ship.ident = canonical; ship.cls = cls; ship.attack = attack; ship.shield = shield;
    ship.speed = speed; ship.hull = 80 + shield * 2; ship.max_hull = ship.hull;
    return ship;
}

string engine::status_name(Status status) {
    if (status == Status::Ready) return "ready";
    if (status == Status::Deployed) return "deployed";
    return "destroyed";
}
