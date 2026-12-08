#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct Profile { i64 hp; i64 power; i64 speed; };
const map<string, Profile> PROFILES = {
    {"light", {60, 12, 3}},
    {"medium", {90, 18, 2}},
    {"heavy", {140, 26, 1}},
};
}

Tank engine::build_tank(const string &ident, const string &kind, i64 x, i64 y) {
    Profile profile = PROFILES.at(kind);
    Tank tank;
    tank.ident = ident;
    tank.kind = kind;
    tank.x = x;
    tank.y = y;
    tank.hp = profile.hp;
    tank.max_hp = profile.hp;
    tank.power = profile.power;
    tank.speed = profile.speed;
    tank.alive = true;
    tank.kills = 0;
    tank.shots = 0;
    tank.score = 0;
    return tank;
}

string engine::render_tank(const Tank &tank) {
    return "TANK id=" + tank.ident + " kind=" + tank.kind + " x=" + to_string(tank.x) +
           " y=" + to_string(tank.y) + " hp=" + to_string(tank.hp) +
           " kills=" + to_string(tank.kills) + " shots=" + to_string(tank.shots) +
           " score=" + to_string(tank.score);
}

bool engine::invariant_ok(const Tank &tank, i64 arena_size) {
    return tank.hp >= 0 && tank.hp <= tank.max_hp && tank.speed > 0 &&
           tank.x >= 0 && tank.x < arena_size && tank.y >= 0 && tank.y < arena_size &&
           tank.alive == (tank.hp > 0);
}
