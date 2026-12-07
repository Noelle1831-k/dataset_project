#include "app.hpp"

#include <cstdio>

static std::string numberString(int value) {
    char buffer[24];
    std::snprintf(buffer, sizeof(buffer), "%d", value);
    return std::string(buffer);
}

std::vector<std::string> doAdd(Arena &arena, History &history, const std::vector<std::string> &args) {
    requireArity(args, 3);
    std::string fid = parseId(args[0]);
    if (arena.find(fid) != nullptr) {
        throw CmdError{"DUP"};
    }
    if (static_cast<int>(arena.fighters.size()) >= MAX_FIGHTERS) {
        throw CmdError{"FULL"};
    }
    int x = parseIntStrict(args[1]);
    int y = parseIntStrict(args[2]);
    if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
        throw CmdError{"RANGE"};
    }
    history.push(arena);
    arena.add(fid, x, y);
    std::vector<std::string> out;
    out.push_back("OK ADD " + fid + " " + numberString(x) + " " + numberString(y) + " " + numberString(MAX_HP));
    return out;
}

std::vector<std::string> doMove(Arena &arena, History &history, const std::vector<std::string> &args) {
    requireArity(args, 3);
    std::string fid = parseId(args[0]);
    Fighter *fighter = arena.find(fid);
    if (fighter == nullptr) {
        throw CmdError{"ID"};
    }
    if (!fighter->alive) {
        throw CmdError{"DEAD"};
    }
    int dx = parseIntStrict(args[1]);
    int dy = parseIntStrict(args[2]);
    if (dx < -8 || dx > 8 || dy < -8 || dy > 8) {
        throw CmdError{"ARG"};
    }
    int nx = fighter->x + dx;
    int ny = fighter->y + dy;
    if (nx < 0) {
        nx = 0;
    }
    if (ny < 0) {
        ny = 0;
    }
    if (nx >= arena.width) {
        nx = arena.width - 1;
    }
    if (ny >= arena.height) {
        ny = arena.height - 1;
    }
    history.push(arena);
    arena.tick += 1;
    arena.moves += 1;
    fighter->x = nx;
    fighter->y = ny;
    std::vector<std::string> out;
    out.push_back("OK MOVE " + fid + " " + numberString(nx) + " " + numberString(ny));
    return out;
}

std::vector<std::string> doAttack(Arena &arena, History &history, const std::vector<std::string> &args) {
    requireArity(args, 2);
    std::string aid = parseId(args[0]);
    std::string tid = parseId(args[1]);
    Fighter *attacker = arena.find(aid);
    if (attacker == nullptr) {
        throw CmdError{"ID"};
    }
    Fighter *target = arena.find(tid);
    if (target == nullptr) {
        throw CmdError{"ID"};
    }
    if (aid == tid) {
        throw CmdError{"ARG"};
    }
    if (!attacker->alive || !target->alive) {
        throw CmdError{"DEAD"};
    }
    int dist = manhattan(attacker->x, attacker->y, target->x, target->y);
    if (dist > weaponRange(attacker->weapon)) {
        throw CmdError{"RANGE"};
    }
    int raw = weaponDamage(attacker->weapon) + attacker->kills * 2;
    int absorbed = target->armor / 3;
    if (absorbed > raw / 3) {
        absorbed = raw / 3;
    }
    int dealt = raw - absorbed;
    history.push(arena);
    arena.tick += 1;
    arena.attacks += 1;
    arena.damage += dealt;
    target->armor -= absorbed;
    target->hp -= dealt;
    std::vector<std::string> out;
    if (target->hp <= 0) {
        target->hp = 0;
        target->alive = false;
        attacker->kills += 1;
        arena.kills += 1;
        out.push_back("ELIM " + tid + " " + aid);
    }
    out.insert(out.begin(), "OK ATTACK " + aid + " " + tid + " " + numberString(dealt) + " " + numberString(target->hp));
    return out;
}

std::vector<std::string> doPickup(Arena &arena, History &history, const std::vector<std::string> &args) {
    requireArity(args, 2);
    std::string fid = parseId(args[0]);
    std::string kind = args[1];
    if (!isWeaponName(kind) && kind != "ARMOR" && kind != "MEDKIT") {
        throw CmdError{"ARG"};
    }
    Fighter *fighter = arena.find(fid);
    if (fighter == nullptr) {
        throw CmdError{"ID"};
    }
    if (!fighter->alive) {
        throw CmdError{"DEAD"};
    }
    history.push(arena);
    arena.tick += 1;
    arena.pickups += 1;
    if (kind == "ARMOR") {
        fighter->armor += 25;
        if (fighter->armor > MAX_ARMOR) {
            fighter->armor = MAX_ARMOR;
        }
    } else if (kind == "MEDKIT") {
        fighter->hp += 30;
        if (fighter->hp > MAX_HP) {
            fighter->hp = MAX_HP;
        }
    } else {
        fighter->weapon = kind;
    }
    std::vector<std::string> out;
    out.push_back("OK PICKUP " + fid + " " + kind + " " + numberString(fighter->hp) + " "
                  + numberString(fighter->armor) + " " + fighter->weapon);
    return out;
}
