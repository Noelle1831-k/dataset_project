#include "app.hpp"

#include <algorithm>

static const int VETERAN_KILLS = 3;
static const int VETERAN_BONUS = 10;
static const int MAX_HP = 1000;
static const int MAX_ATK = 500;
static const int MAX_TICKS = 1000;

int damageOf(const Unit &unit) {
    if (unit.kills >= VETERAN_KILLS) {
        return unit.atk + VETERAN_BONUS;
    }
    return unit.atk;
}

Unit *pickTarget(Arena &arena, const Unit &attacker) {
    Unit *best = nullptr;
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        Unit &unit = arena.order[i];
        if (!isAliveUnit(unit)) {
            continue;
        }
        if (unit.team == attacker.team) {
            continue;
        }
        if (best == nullptr) {
            best = &unit;
        } else if (unit.hp < best->hp) {
            best = &unit;
        } else if (unit.hp == best->hp && unit.uid < best->uid) {
            best = &unit;
        }
    }
    return best;
}

int applyAttack(Arena &arena, Unit &attacker, Unit &target) {
    int raw = damageOf(attacker);
    int applied = raw;
    if (applied > target.hp) {
        applied = target.hp;
    }
    target.hp = target.hp - applied;
    arena.damageTotal += applied;
    if (target.hp <= 0) {
        target.hp = 0;
        target.alive = false;
        attacker.kills += 1;
    }
    return applied;
}

static bool uidLess(const Unit *left, const Unit *right) {
    return left->uid < right->uid;
}

std::vector<std::string> cmdAdd(Arena &arena, History &history,
                                const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 5) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &uid = tokens[1];
    if (!validId(uid)) {
        out.push_back("ERR ARG");
        return out;
    }
    bool teamOk = false;
    std::string team = parseTeam(tokens[2], teamOk);
    if (!teamOk) {
        out.push_back("ERR ARG");
        return out;
    }
    int hp = 0;
    if (!parseRanged(tokens[3], 1, MAX_HP, hp)) {
        out.push_back("ERR ARG");
        return out;
    }
    int atk = 0;
    if (!parseRanged(tokens[4], 1, MAX_ATK, atk)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (findUnit(arena, uid) != nullptr) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    if (isFullArena(arena)) {
        out.push_back("ERR CAPACITY");
        return out;
    }
    history.record(arena);
    Unit unit;
    unit.uid = uid;
    unit.team = team[0];
    unit.hp = hp;
    unit.maxHp = hp;
    unit.atk = atk;
    unit.kills = 0;
    unit.alive = true;
    insertUnit(arena, unit);
    out.push_back("OK ADD " + uid + " " + team + " " + std::to_string(hp)
                  + " " + std::to_string(atk));
    return out;
}

std::vector<std::string> cmdAct(Arena &arena, History &history,
                                const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    Unit *attacker = findUnit(arena, tokens[1]);
    if (attacker == nullptr || !validId(tokens[1])) {
        out.push_back("ERR NO_UNIT");
        return out;
    }
    if (!validId(tokens[2])) {
        out.push_back("ERR NO_TARGET");
        return out;
    }
    if (tokens[1] == tokens[2]) {
        out.push_back("ERR SELF_TARGET");
        return out;
    }
    Unit *target = findUnit(arena, tokens[2]);
    if (target == nullptr || !isAliveUnit(*target)) {
        out.push_back("ERR NO_TARGET");
        return out;
    }
    if (!isAliveUnit(*attacker)) {
        out.push_back("ERR DEAD_ATTACKER");
        return out;
    }
    if (attacker->team == target->team) {
        out.push_back("ERR FRIENDLY_FIRE");
        return out;
    }
    history.record(arena);
    int applied = applyAttack(arena, *attacker, *target);
    out.push_back("OK ACT " + attacker->uid + " " + target->uid + " "
                  + std::to_string(applied) + " " + std::to_string(target->hp)
                  + " " + std::to_string(attacker->kills));
    return out;
}

std::vector<std::string> cmdStep(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int ticks = 0;
    if (!parseRanged(tokens[1], 1, MAX_TICKS, ticks)) {
        out.push_back("ERR ARG");
        return out;
    }
    history.record(arena);
    int ran = 0;
    int eliminated = 0;
    for (int tick = 0; tick < ticks; tick += 1) {
        std::vector<Unit *> attackers;
        for (std::size_t i = 0; i < arena.order.size(); i += 1) {
            if (isAliveUnit(arena.order[i])) {
                attackers.push_back(&arena.order[i]);
            }
        }
        std::sort(attackers.begin(), attackers.end(), uidLess);
        if (attackers.empty()) {
            break;
        }
        if (pickTarget(arena, *attackers[0]) == nullptr) {
            break;
        }
        ran += 1;
        for (std::size_t i = 0; i < attackers.size(); i += 1) {
            Unit *attacker = attackers[i];
            if (!isAliveUnit(*attacker)) {
                continue;
            }
            Unit *target = pickTarget(arena, *attacker);
            if (target == nullptr) {
                break;
            }
            int beforeHp = target->hp;
            applyAttack(arena, *attacker, *target);
            if (target->hp == 0 && beforeHp > 0) {
                eliminated += 1;
            }
        }
    }
    out.push_back("OK STEP " + std::to_string(ticks) + " " + std::to_string(ran)
                  + " " + std::to_string(eliminated));
    return out;
}
