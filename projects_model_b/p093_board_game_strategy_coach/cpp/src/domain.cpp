#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int role_bonus(int role) {
    switch (role) {
        case 1: return 7;
        case 2: return 12;
        case 3: return 5;
        case 4: return 9;
        default: return -1;
    }
}
} // namespace

optional<Player> engine::dom_make(const string &ident, int role, int pos, int res, int goal) {
    if (role_bonus(role) < 0 || pos < 0 || pos > 23 || res < 0 || res > 1000) return nullopt;
    if (goal < 0 || goal > 100) return nullopt;
    return Player{ident, role, pos, res, goal};
}

i64 engine::dom_score(const Player &player, i64 target) {
    i64 raw = static_cast<i64>(player.pos) * 11 + static_cast<i64>(player.res) * 2;
    raw += static_cast<i64>(player.goal) * 37 + role_bonus(player.role);
    if (player.goal >= target) raw += 100;
    return min<i64>(9999, raw);
}

string engine::dom_status(const Player &player, i64 target) {
    if (player.goal >= target) return "WINNING";
    if (player.pos >= 18 && player.res >= 250) return "PRESSURE";
    if (player.pos >= 12) return "MIDGAME";
    return "OPENING";
}

Advice engine::dom_advise(const Player &player, i64 target) {
    if (player.goal >= target) return Advice{"HOLD", "GOAL_MET"};
    if (player.res >= 250) return Advice{"BUILD", "RESERVE_READY"};
    if (player.pos % 3 == 0) return Advice{"SCOUT", "SCOUT_ROUTE"};
    return Advice{"ADVANCE", "ADVANCE_LINE"};
}

Player engine::dom_changed(const Player &player, int pos, int res, int goal) {
    Player result = player;
    result.pos = pos;
    result.res = res;
    result.goal = goal;
    return result;
}
