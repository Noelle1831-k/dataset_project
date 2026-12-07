#include "common.hpp"
using namespace std;
using namespace engine;

Mutation OperationEngine::initialize(const string &count_raw) {
    if (registry.initialized) return Mutation{Status::BadArg, "ERR STATE"};
    i64 count = 0;
    string error;
    if (!parse_integer(count_raw, 2, 12, count, error)) return Mutation{Status::BadArg, error};
    journal.clear();
    journal.record("init", registry);
    registry.create_world(static_cast<int>(count));
    Mutation result;
    result.provinces = count;
    result.turn = 0;
    return result;
}

Mutation OperationEngine::register_army(const string &aid, const string &owner, const string &strength_raw) {
    if (!registry.initialized) return Mutation{Status::BadArg, "ERR STATE"};
    string error;
    if (!parse_identifier(aid, error) || !parse_identifier(owner, error) || owner == "none") {
        return Mutation{Status::BadArg, "ERR ARG"};
    }
    i64 strength = 0;
    if (!parse_integer(strength_raw, 1, 999, strength, error)) return Mutation{Status::BadArg, error};
    if (registry.get_army(aid) != nullptr) return Mutation{Status::BadArg, "ERR EXISTS"};
    journal.record("register", registry);
    Army army = registry.add_army(aid, owner, strength);
    Mutation result;
    result.turn = registry.turn;
    result.army = army.aid;
    result.owner = army.owner;
    result.strength = army.strength;
    return result;
}

Mutation OperationEngine::act(const string &aid, const string &pid) {
    if (!registry.initialized) return Mutation{Status::BadArg, "ERR STATE"};
    Army *army = registry.get_army(aid);
    Province *province = registry.get_province(pid);
    if (army == nullptr || province == nullptr) return Mutation{Status::NotFound, "ERR NOTFOUND"};
    journal.record("act", registry);
    Mutation result;
    result.army = army->aid;
    result.target = province->pid;
    if (army->owner == province->owner) {
        province->garrison += army->strength;
        registry.remove_army(army->aid);
        result.result = "reinforced";
        result.strength = 0;
    } else {
        i64 attack = attack_power(*army, *province);
        i64 defense = defense_power(*province);
        if (attack >= defense) {
            province->owner = army->owner;
            province->garrison = 1 + (attack - defense) / 5;
            army->strength = max(static_cast<i64>(1), army->strength - defense / 7);
            result.result = "captured";
        } else {
            province->garrison = max(static_cast<i64>(1), province->garrison - attack / 6);
            army->strength = max(static_cast<i64>(1), army->strength - defense / 6);
            result.result = "repelled";
        }
        army->location = province->pid;
        result.strength = army->strength;
    }
    registry.turn += 1;
    result.turn = registry.turn;
    result.province_owner = province->owner;
    result.garrison = province->garrison;
    return result;
}
