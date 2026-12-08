#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string apply_action(Hero &hero, const string &action, i64 power) {
    if (action == "attack") {
        i64 threat = hero.floor * 8 + 20;
        i64 strike = hero.atk + power;
        if (strike >= threat) {
            hero.kills += 1;
            hero.gold += 8 + hero.floor;
            return "win";
        }
        i64 damage = (threat - strike) / 2 + 1;
        hero.hp -= damage;
        hero.gold = max<i64>(0, hero.gold - damage / 2);
        return hero.hp == 0 ? "down" : "hurt";
    }
    if (action == "guard") {
        hero.hp = min(hero.max_hp, hero.hp + hero.def + power / 2 + 2);
        return "guard";
    }
    if (action == "search") {
        hero.gold += power * 3 + hero.floor * 2 + 5;
        i64 trap = power < 8 ? 0 : (power - 8) / 2 + 1;
        hero.hp -= trap;
        return hero.hp == 0 ? "down" : (trap == 0 ? "loot" : "trap");
    }
    hero.hp = min(hero.max_hp, hero.hp + 4 + power);
    return "rest";
}
}

string OperationEngine::register_hero(const Values &values, const string &id) {
    if (!dom_valid_id(id) || values.count("class") == 0) {
        return "ERR ARGS";
    }
    string cls = lex_normalized(values.at("class"));
    if (find(kClasses.begin(), kClasses.end(), cls) == kClasses.end()) {
        return "ERR CLASS";
    }
    i64 hp = 0;
    i64 atk = 0;
    i64 def = 0;
    i64 gold = 0;
    i64 floor = 0;
    struct Slot {
        const char *key;
        i64 *target;
    };
    Slot slots[] = {{"hp", &hp}, {"atk", &atk}, {"def", &def},
                    {"gold", &gold}, {"floor", &floor}};
    for (const Slot &slot : slots) {
        if (values.count(slot.key) == 0) {
            return "ERR ARGS";
        }
        pair<i64, i64> bounds = kLimits.at(slot.key);
        if (!lex_to_int(values.at(slot.key), bounds.first, bounds.second, *slot.target)) {
            return "ERR ARGS";
        }
    }
    Hero hero = dom_make(id, cls, hp, atk, def, gold, floor);
    if (!registry_.add(hero)) {
        return "ERR DUP_ID";
    }
    return "OK REGISTER id=" + id + " score=" + to_string(hero.score);
}

string OperationEngine::act(const Values &values, const string &id) {
    string action = lex_normalized(values.at("action"));
    i64 power = 0;
    bool power_ok = lex_to_int(values.at("power"), 0, 99, power);
    if (find(kActions.begin(), kActions.end(), action) == kActions.end()) {
        return "ERR ACTION";
    }
    if (!power_ok) {
        return "ERR ARGS";
    }
    Hero hero;
    if (!registry_.find(id, hero)) {
        return "ERR NOTFOUND";
    }
    if (hero.status == LifeStatus::Fallen) {
        return "ERR DEAD";
    }
    journal_.record(hero);
    hero.turns += 1;
    string result = apply_action(hero, action, power);
    dom_refresh(hero);
    registry_.replace(hero);
    registry_.note_action();
    return "OK ACT id=" + id + " action=" + action + " result=" + result
        + " hp=" + to_string(hero.hp) + " gold=" + to_string(hero.gold)
        + " score=" + to_string(hero.score);
}

string OperationEngine::rollback(const string &id, bool valid_steps, i64 steps) {
    if (!valid_steps) {
        return "ERR ARGS";
    }
    Hero current;
    if (!registry_.find(id, current)) {
        return "ERR NOTFOUND";
    }
    Hero snapshot;
    if (!journal_.replay(id, steps, snapshot)) {
        return "ERR HISTORY";
    }
    registry_.replace(snapshot);
    registry_.note_rollback();
    Hero restored;
    registry_.find(id, restored);
    return "OK ROLLBACK id=" + id + " steps=" + to_string(steps)
        + " score=" + to_string(restored.score) + " turns=" + to_string(restored.turns);
}
