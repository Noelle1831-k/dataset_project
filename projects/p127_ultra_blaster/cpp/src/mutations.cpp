#include "app.hpp"

namespace {
const int UPGRADE_HULL_COST = 30;
const int UPGRADE_FUEL_COST = 15;
const int UPGRADE_BLASTER_COST = 50;
}

string op_spawn(State &state, vector<State> &hist, const vector<string> &args) {
    if (state.over) {
        return fail("GAME_OVER");
    }
    if (args.size() != 5) {
        return fail("ARGS");
    }
    string eid;
    if (!parse_id(args[0], eid)) {
        return fail("SYNTAX");
    }
    int x = 0;
    int y = 0;
    int hp = 0;
    int value = 0;
    bool ok = bounded_uint(args[1], 0, state.width - 1, x);
    ok = ok && bounded_uint(args[2], 0, state.height - 1, y);
    ok = ok && bounded_uint(args[3], 1, 9999, hp);
    ok = ok && bounded_uint(args[4], 0, 9999, value);
    if (!ok) {
        return fail("DOMAIN");
    }
    if (find_enemy(state, eid) != nullptr) {
        return fail("DUPLICATE");
    }
    history_record(hist, state);
    state.enemies.push_back(Enemy{eid, x, y, hp, value, true});
    return "OK SPAWN " + eid;
}

string op_move(State &state, vector<State> &hist, const vector<string> &args) {
    if (state.over) {
        return fail("GAME_OVER");
    }
    if (args.size() != 2) {
        return fail("ARGS");
    }
    int dx = 0;
    int dy = 0;
    if (!bounded(args[0], -10, 10, dx) || !bounded(args[1], -10, 10, dy)) {
        return fail("DOMAIN");
    }
    int cost = abs_int(dx) + abs_int(dy);
    if (cost > state.fuel) {
        return fail("FUEL");
    }
    history_record(hist, state);
    state.fuel -= cost;
    state.tick += 1;
    state.px = clamp_int(state.px + dx, 0, state.width - 1);
    state.py = clamp_int(state.py + dy, 0, state.height - 1);
    vector<Enemy *> alive = alive_enemies(state);
    for (size_t i = 0; i < alive.size(); i += 1) {
        Enemy *enemy = alive[i];
        if (chebyshev(enemy->x, enemy->y, state.px, state.py) <= 1) {
            int damage = enemy->hp;
            if (damage < 2) {
                damage = 2;
            }
            state.hull -= damage;
            state.collisions += 1;
        }
    }
    if (state.hull <= 0) {
        state.hull = 0;
        state.over = true;
    }
    return "OK MOVE " + to_string(state.px) + " " + to_string(state.py) + " " + to_string(state.hull);
}

string op_fire(State &state, vector<State> &hist, const vector<string> &args) {
    if (state.over) {
        return fail("GAME_OVER");
    }
    if (args.size() != 1) {
        return fail("ARGS");
    }
    string eid;
    if (!parse_id(args[0], eid)) {
        return fail("SYNTAX");
    }
    Enemy *enemy = find_enemy(state, eid);
    if (enemy == nullptr || !enemy->alive) {
        return fail("NO_TARGET");
    }
    int reach = 2 + state.level;
    if (chebyshev(enemy->x, enemy->y, state.px, state.py) > reach) {
        return fail("RANGE");
    }
    history_record(hist, state);
    enemy->alive = false;
    state.kills += 1;
    state.score += enemy->value + 2 * enemy->hp;
    state.credits += enemy->value;
    state.tick += 1;
    if (state.kills % 5 == 0 && state.level < LEVEL_CAP) {
        state.level += 1;
    }
    return "OK FIRE " + eid + " " + to_string(state.score);
}

string op_upgrade(State &state, vector<State> &hist, const vector<string> &args) {
    if (state.over) {
        return fail("GAME_OVER");
    }
    if (args.size() != 2) {
        return fail("ARGS");
    }
    string kind = upper_text(args[0]);
    if (kind != "HULL" && kind != "FUEL" && kind != "BLASTER") {
        return fail("DOMAIN");
    }
    int units = 0;
    if (!bounded_uint(args[1], 1, 10, units)) {
        return fail("DOMAIN");
    }
    int cost = UPGRADE_HULL_COST * units;
    if (kind == "FUEL") {
        cost = UPGRADE_FUEL_COST * units;
    } else if (kind == "BLASTER") {
        cost = UPGRADE_BLASTER_COST * units;
    }
    if (cost > state.credits) {
        return fail("CREDITS");
    }
    if (kind == "HULL" && state.hull >= HULL_CAP) {
        return fail("CAP");
    }
    if (kind == "FUEL" && state.fuel >= FUEL_CAP) {
        return fail("CAP");
    }
    if (kind == "BLASTER" && state.level >= LEVEL_CAP) {
        return fail("CAP");
    }
    history_record(hist, state);
    state.credits -= cost;
    state.tick += 1;
    if (kind == "HULL") {
        state.hull = clamp_int(state.hull + 10 * units, 0, HULL_CAP);
    } else if (kind == "FUEL") {
        state.fuel = clamp_int(state.fuel + 20 * units, 0, FUEL_CAP);
    } else {
        state.level = clamp_int(state.level + units, 1, LEVEL_CAP);
    }
    return "OK UPGRADE " + kind + " " + to_string(state.level);
}
