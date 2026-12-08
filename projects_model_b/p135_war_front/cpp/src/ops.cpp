#include "common.hpp"

using namespace std;

namespace engine {

namespace {

void require_arity(const vector<string>& args, size_t count) {
    if (args.size() != count) {
        fail("SYNTAX");
    }
}

vector<Unit*> front_units(Registry& registry, const string& front) {
    vector<Unit*> targets;
    for (auto& entry : registry.units) {
        Unit& unit = entry.second;
        if (unit.front == front && unit.status == kDeployed && is_live(unit)) {
            targets.push_back(&unit);
        }
    }
    return targets;
}

}  // namespace

vector<string> apply_register(Registry& registry, Journal& journal,
                              const vector<string>& args) {
    require_arity(args, 4);
    string uid = decode_id(args[0]);
    string kind = decode_kind(args[1]);
    i64 strength = decode_uint(args[2], 0, MAX_STAT);
    i64 supply = decode_uint(args[3], 0, MAX_STAT);
    if (registry.find(uid) != nullptr) {
        fail("DUP_ID");
    }
    journal.record(registry);
    Unit unit = build_unit(uid, kind, strength, supply);
    if (!registry.add(unit)) {
        fail("CAPACITY");
    }
    return {"OK REGISTER " + uid + " " + to_string(unit.power())};
}

vector<string> apply_mobilize(Registry& registry, Journal& journal,
                              const vector<string>& args) {
    require_arity(args, 2);
    string uid = decode_id(args[0]);
    string front = decode_front(args[1]);
    Unit* unit = registry.find(uid);
    if (unit == nullptr) {
        fail("NOT_FOUND", Status::NotFound);
    }
    if (unit->status == kDestroyed) {
        fail("DESTROYED", Status::Empty);
    }
    i64 cost = move_cost(unit->kind);
    if (unit->supply < cost) {
        fail("SUPPLY_LOW", Status::Empty);
    }
    journal.record(registry);
    unit->supply -= cost;
    unit->front = front;
    unit->status = kDeployed;
    return {"OK MOBILIZE " + uid + " " + front + " " + to_string(unit->supply)};
}

vector<string> apply_engage(Registry& registry, Journal& journal,
                            const vector<string>& args) {
    require_arity(args, 2);
    string front = decode_front(args[0]);
    i64 intensity = decode_uint(args[1], 1, 500);
    vector<Unit*> targets = front_units(registry, front);
    if (targets.empty()) {
        fail("EMPTY_FRONT", Status::Empty);
    }
    i64 attack = 0;
    for (const Unit* unit : targets) {
        attack += unit->power();
    }
    i64 defense = intensity * 100;
    bool victory = attack >= defense;
    i64 damage = victory ? intensity / 3 : intensity / 2 + 1;
    i64 drain = intensity / 4 + 1;
    journal.record(registry);
    for (Unit* unit : targets) {
        bool was_live = is_live(*unit);
        apply_damage(*unit, damage, drain);
        if (was_live && unit->status == kDestroyed) {
            registry.destroyed += 1;
        }
    }
    string verdict = victory ? "WIN" : "LOSS";
    return {"OK ENGAGE " + front + " " + verdict + " " + to_string(attack) +
            " " + to_string(defense) + " " + to_string(damage)};
}

}  // namespace engine
