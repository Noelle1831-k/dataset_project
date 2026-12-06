#include "app.hpp"

using namespace std;

static int bite_damage(const string &kind) {
    if (kind == "GRUNT") {
        return 3;
    }
    if (kind == "SWARM") {
        return 1;
    }
    if (kind == "BRUTE") {
        return 8;
    }
    if (kind == "ELITE") {
        return 5;
    }
    return 0;
}

static bool lookup_weapon(const string &name, int &damage, int &cost, int &reach) {    if (name == "PISTOL") {
        damage = 7;
        cost = 1;
        reach = 4;
        return true;
    }
    if (name == "RIFLE") {
        damage = 16;
        cost = 2;
        reach = 9;
        return true;
    }
    if (name == "CANNON") {
        damage = 34;
        cost = 4;
        reach = 14;
        return true;
    }
    return false;
}

void guard_init(const GameState &state) {
    if (!state.initialized) {
        throw CmdError("NO_INIT");
    }
}

void guard_alive(const GameState &state) {
    guard_init(state);
    if (!state.alive) {
        throw CmdError("DEAD");
    }
}

string cmd_init(GameState &state, const vector<string> &args) {
    if (args.size() != 4) {
        throw CmdError("ARGS");
    }
    int radius = parse_int(args[0], 1, 100000);
    int interval = parse_int(args[1], 1, 1000);
    int amount = parse_int(args[2], 1, 1000);
    int player_hp = parse_int(args[3], 1, 100000);
    reset_state(state, radius, interval, amount, player_hp);
    return "OK INIT radius=" + to_string(radius);
}

string cmd_spawn(GameState &state, const vector<string> &args) {
    guard_alive(state);
    if (args.size() != 6) {
        throw CmdError("ARGS");
    }
    string eid = parse_id(args[0]);
    string kind = parse_kind(args[1]);
    int hp = parse_int(args[2], 1, 10000);
    int bounty = parse_int(args[3], 0, 100000);
    int dist = parse_int(args[4], 1, 100000);
    int speed = parse_int(args[5], 1, 10);
    if (find_enemy(state, eid) != nullptr) {
        throw CmdError("DUP_ID");
    }
    if (static_cast<int>(state.enemies.size()) >= MAX_ENEMIES) {
        throw CmdError("CAP");
    }
    if (dist > state.arena) {
        throw CmdError("RANGE");
    }
    Enemy unit;
    unit.eid = eid;
    unit.kind = kind;
    unit.hp = hp;
    unit.bounty = bounty;
    unit.dist = dist;
    unit.speed = speed;
    add_enemy(state, unit);
    return "OK SPAWN " + eid;
}

string cmd_attack(GameState &state, const vector<string> &args) {
    guard_alive(state);
    if (args.size() != 2) {
        throw CmdError("ARGS");
    }
    string eid = parse_id(args[0]);
    int damage = 0;
    int cost = 0;
    int reach = 0;
    if (!lookup_weapon(args[1], damage, cost, reach)) {
        throw CmdError("WEAPON");
    }
    Enemy *target = find_enemy(state, eid);
    if (target == nullptr) {
        throw CmdError("NO_TARGET");
    }
    if (state.ammo < cost) {
        throw CmdError("AMMO");
    }
    if (target->dist > reach) {
        throw CmdError("OUT_OF_RANGE");
    }
    state.ammo -= cost;
    state.shots += 1;
    state.hits += 1;
    damage += state.combo * 2;
    target->hp -= damage;
    if (target->hp > 0) {
        state.combo = 0;
        return "HIT " + eid + " hp=" + to_string(target->hp) + " combo=" + to_string(state.combo);
    }
    int bonus = target->bounty * (10 + state.combo) / 10;
    state.score += bonus;
    state.kills += 1;
    state.combo += 1;
    if (state.combo > 10) {
        state.combo = 10;
    }
    if (state.combo > state.best_combo) {
        state.best_combo = state.combo;
    }
    drop_enemy(state, eid);
    return "KILL " + eid + " score=" + to_string(state.score) + " combo=" + to_string(state.combo);
}

string cmd_tick(GameState &state, const vector<string> &args) {
    guard_alive(state);
    if (args.size() != 1) {
        throw CmdError("ARGS");
    }
    int n = parse_int_code(args[0], 1, 1000, "TICK");
    int swept = 0;
    for (int step = 0; step < n; step += 1) {
        state.tick += 1;
        state.ammo = min(AMMO_CAP, state.ammo + 3);
        for (size_t index = 0; index < state.enemies.size(); index += 1) {
            int moved = state.enemies[index].dist - state.enemies[index].speed;
            state.enemies[index].dist = moved > 0 ? moved : 0;
        }
        vector<Enemy> ordered = state.enemies;
        sort(ordered.begin(), ordered.end(), [](const Enemy &left, const Enemy &right) {
            return left.eid < right.eid;
        });
        for (size_t index = 0; index < ordered.size(); index += 1) {
            if (ordered[index].dist == 0) {
                state.hp -= bite_damage(ordered[index].kind);
            }
        }
        if (state.hp <= 0) {
            state.hp = 0;
            state.alive = false;
            return "DIED tick=" + to_string(state.tick) + " score=" + to_string(state.score) +
                   " kills=" + to_string(state.kills);
        }
        if (state.tick % state.shrink_interval == 0) {
            state.arena -= state.shrink_amount;
            if (state.arena < 1) {
                state.arena = 1;
            }
            vector<Enemy> kept;
            for (size_t index = 0; index < state.enemies.size(); index += 1) {
                if (state.enemies[index].dist > state.arena) {
                    swept += 1;
                } else {
                    kept.push_back(state.enemies[index]);
                }
            }
            state.enemies = kept;
        }
    }
    return "TICK tick=" + to_string(state.tick) + " arena=" + to_string(state.arena) +
           " hp=" + to_string(state.hp) + " ammo=" + to_string(state.ammo) +
           " swept=" + to_string(swept) + " score=" + to_string(state.score);
}

bool is_mutating(const string &verb) {
    return verb == "SPAWN" || verb == "ATTACK" || verb == "TICK";
}
