#include "app.hpp"

using namespace std;

static bool targetBefore(const Character &candidate, const Character &best) {
    if (candidate.spd != best.spd) {
        return candidate.spd > best.spd;
    }
    if (candidate.hp != best.hp) {
        return candidate.hp < best.hp;
    }
    return candidate.id < best.id;
}

string addCharacter(Battle &battle, History &history,
                    const vector<string> &args) {
    AddArgs parsed = parseAdd(args);
    if (battle.find(parsed.id) >= 0) {
        throw ParseError("ERR_DUP_ID");
    }
    if (static_cast<int>(battle.chars.size()) >= MAX_CHARS) {
        throw ParseError("ERR_FULL");
    }
    history.record(battle, "ADD");
    Character unit;
    unit.id = parsed.id;
    unit.team = parsed.team;
    unit.hp = parsed.hp;
    unit.atk = parsed.atk;
    unit.def = parsed.def;
    unit.spd = parsed.spd;
    battle.chars.push_back(unit);
    return "OK ADD " + parsed.id;
}

string updateCharacter(Battle &battle, History &history,
                       const vector<string> &args) {
    UpdateArgs parsed = parseUpdate(args);
    int index = battle.find(parsed.id);
    if (index < 0) {
        throw ParseError("ERR_NOT_FOUND");
    }
    history.record(battle, "UPDATE");
    Character *unit = battle.at(index);
    if (parsed.is_team) {
        unit->team = parsed.team;
    } else if (parsed.field == "hp") {
        unit->hp = parsed.number;
    } else if (parsed.field == "atk") {
        unit->atk = parsed.number;
    } else if (parsed.field == "def") {
        unit->def = parsed.number;
    } else {
        unit->spd = parsed.number;
    }
    string value = parsed.is_team ? string(1, parsed.team) : to_string(parsed.number);
    return "OK UPDATE " + parsed.id + " " + parsed.field + " " + value;
}

string deleteCharacter(Battle &battle, History &history,
                       const vector<string> &args) {
    if (args.size() != 1) {
        throw ParseError("ERR_ARG_COUNT");
    }
    if (!isValidId(args[0])) {
        throw ParseError("ERR_ID");
    }
    int index = battle.find(args[0]);
    if (index < 0) {
        throw ParseError("ERR_NOT_FOUND");
    }
    history.record(battle, "DELETE");
    battle.chars.erase(battle.chars.begin() + index);
    return "OK DELETE " + args[0];
}

string stepBattle(Battle &battle, History &history,
                  const vector<string> &args) {
    if (!args.empty()) {
        throw ParseError("ERR_ARG_COUNT");
    }
    if (battle.living("A").empty() || battle.living("B").empty()) {
        throw ParseError("ERR_BATTLE");
    }
    history.record(battle, "STEP");
    vector<Character *> actors = battle.living();
    sort(actors.begin(), actors.end(), [](const Character *left, const Character *right) {
        if (left->spd != right->spd) {
            return left->spd > right->spd;
        }
        return left->id < right->id;
    });
    int hits = 0;
    int knockouts = 0;
    for (Character *actor : actors) {
        if (actor->hp <= 0) {
            continue;
        }
        Character *target = nullptr;
        for (Character &unit : battle.chars) {
            if (unit.hp <= 0 || unit.team == actor->team) {
                continue;
            }
            if (target == nullptr || targetBefore(unit, *target)) {
                target = &unit;
            }
        }
        if (target == nullptr) {
            break;
        }
        int damage = actor->atk - target->def / 2;
        if (damage < 1) {
            damage = 1;
        }
        target->hp -= damage;
        if (target->hp < 0) {
            target->hp = 0;
        }
        hits += 1;
        if (target->hp == 0) {
            knockouts += 1;
        }
    }
    battle.turn += 1;
    return "OK STEP " + to_string(battle.turn) + " " + to_string(hits)
        + " " + to_string(knockouts);
}
