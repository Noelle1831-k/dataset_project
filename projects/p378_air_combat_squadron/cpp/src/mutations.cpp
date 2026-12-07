#include "app.hpp"

using namespace std;

static int floor_div(int value, int divisor) {
    if (value < 0) {
        return 0;
    }
    return value / divisor;
}

void resolve_dogfight(const Plane &plane, int enemy_hp, int enemy_atk, int enemy_def, bool &win, int &rounds, int &damage) {
    int plane_hp = 100 + plane.defense;
    int hp_left = enemy_hp;
    rounds = 0;
    while (rounds < 24 && hp_left > 0 && plane_hp > 0) {
        rounds += 1;
        int strike = plane.atk * 2 - enemy_def;
        if (strike < 1) {
            strike = 1;
        }
        hp_left -= strike;
        if (hp_left <= 0) {
            break;
        }
        int counter = enemy_atk - floor_div(plane.defense, 2);
        if (counter < 1) {
            counter = 1;
        }
        plane_hp -= counter;
    }
    damage = 100 + plane.defense - plane_hp;
    if (damage < 0) {
        damage = 0;
    }
    win = hp_left <= 0;
}

string cmd_add(Squadron &sq, const vector<string> &args, History &hist) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    if (args.size() != 7) {
        return "ERR ARG";
    }
    string pid;
    int atk = 0;
    int dfn = 0;
    int spd = 0;
    int cost = 0;
    if (!parse_word(args[1], 16, pid) || !valid_class(args[2])) {
        return "ERR ARG";
    }
    if (!parse_int(args[3], 0, MAX_STAT, atk) || !parse_int(args[4], 0, MAX_STAT, dfn) || !parse_int(args[5], 0, MAX_STAT, spd)) {
        return "ERR ARG";
    }
    if (!parse_int(args[6], 1, 100000, cost)) {
        return "ERR ARG";
    }
    if (sq.find(pid) != nullptr) {
        return "ERR DUP_ID";
    }
    if (cost > sq.credits) {
        return "ERR CREDITS";
    }
    hist.push(sq);
    sq.credits -= cost;
    sq.turn += 1;
    sq.insert(Plane(pid, args[2], atk, dfn, spd, cost));
    return "OK ADD " + pid + " " + to_string(sq.credits);
}

string cmd_upgrade(Squadron &sq, const vector<string> &args, History &hist) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    if (args.size() != 4) {
        return "ERR ARG";
    }
    string pid;
    int amount = 0;
    if (!parse_word(args[1], 16, pid) || !valid_stat_field(args[2])) {
        return "ERR ARG";
    }
    if (!parse_int(args[3], 1, 20, amount)) {
        return "ERR ARG";
    }
    Plane *plane = sq.find(pid);
    if (plane == nullptr) {
        return "ERR NO_ID";
    }
    int current = plane->field_value(args[2]);
    if (current + amount > MAX_STAT) {
        return "ERR LIMIT";
    }
    int price = amount * 12;
    if (price > sq.credits) {
        return "ERR CREDITS";
    }
    hist.push(sq);
    plane->set_field(args[2], current + amount);
    sq.credits -= price;
    sq.turn += 1;
    return "OK UPGRADE " + pid + " " + args[2] + " " + to_string(current + amount) + " " + to_string(sq.credits);
}

string cmd_mission(Squadron &sq, const vector<string> &args, History &hist) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    if (args.size() != 5) {
        return "ERR ARG";
    }
    string pid;
    int enemy_hp = 0;
    int enemy_atk = 0;
    int enemy_def = 0;
    if (!parse_word(args[1], 16, pid)) {
        return "ERR ARG";
    }
    if (!parse_int(args[2], 1, 1000, enemy_hp) || !parse_int(args[3], 0, 100, enemy_atk) || !parse_int(args[4], 0, 100, enemy_def)) {
        return "ERR ARG";
    }
    Plane *plane = sq.find(pid);
    if (plane == nullptr) {
        return "ERR NO_ID";
    }
    int fuel_cost = 12 + enemy_hp / 10;
    if (sq.fuel < fuel_cost) {
        return "ERR FUEL";
    }
    hist.push(sq);
    sq.fuel -= fuel_cost;
    sq.turn += 1;
    plane->missions += 1;
    bool win = false;
    int rounds = 0;
    int damage = 0;
    resolve_dogfight(*plane, enemy_hp, enemy_atk, enemy_def, win, rounds, damage);
    int reward = 0;
    if (win) {
        plane->kills += 1;
        reward = 50 + enemy_hp / 2;
        sq.credits += reward;
    }
    plane->damage += damage;
    string tag = win ? "WIN" : "LOSE";
    return "OK MISSION " + pid + " " + tag + " " + to_string(rounds) + " " + to_string(damage) + " " + to_string(reward);
}
