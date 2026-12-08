#include "common.hpp"

using namespace std;

namespace engine {

const char* const kReserve = "RESERVE";
const char* const kDeployed = "DEPLOYED";
const char* const kDestroyed = "DESTROYED";
const char* const kNoFront = "-";

namespace {

const map<string, i64>& bonus_table() {
    static const map<string, i64> table = {
        {"INFANTRY", 100}, {"ARMOR", 160}, {"ARTILLERY", 140}, {"RECON", 80}};
    return table;
}

const map<string, i64>& cost_table() {
    static const map<string, i64> table = {
        {"INFANTRY", 5}, {"ARMOR", 12}, {"ARTILLERY", 9}, {"RECON", 4}};
    return table;
}

}  // namespace

bool valid_kind(const string& kind) {
    return bonus_table().count(kind) > 0;
}

bool valid_status(const string& status) {
    return status == kReserve || status == kDeployed || status == kDestroyed;
}

i64 kind_bonus(const string& kind) {
    auto entry = bonus_table().find(kind);
    if (entry == bonus_table().end()) {
        fail("BAD_KIND");
    }
    return entry->second;
}

i64 move_cost(const string& kind) {
    auto entry = cost_table().find(kind);
    if (entry == cost_table().end()) {
        fail("BAD_KIND");
    }
    return entry->second;
}

i64 Unit::power() const {
    return (strength * 3 + supply * 2 + kind_bonus(kind)) / 5;
}

Unit build_unit(const string& uid, const string& kind, i64 strength,
                i64 supply) {
    Unit unit;
    unit.uid = uid;
    unit.kind = kind;
    unit.strength = max<i64>(0, min<i64>(MAX_STAT, strength));
    unit.supply = max<i64>(0, min<i64>(MAX_STAT, supply));
    unit.front = kNoFront;
    unit.status = kReserve;
    return unit;
}

bool is_live(const Unit& unit) {
    return unit.status != kDestroyed;
}

void apply_damage(Unit& unit, i64 damage, i64 drain) {
    unit.strength = damage > unit.strength ? 0 : unit.strength - damage;
    unit.supply = drain > unit.supply ? 0 : unit.supply - drain;
    if (unit.strength == 0) {
        unit.status = kDestroyed;
        unit.front = kNoFront;
        unit.supply = 0;
    }
}

}  // namespace engine
