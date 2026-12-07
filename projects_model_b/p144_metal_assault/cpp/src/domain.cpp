#include "common.hpp"

namespace engine {
using namespace std;

i64 roleBonus(const string &role) {
    if (role == "ASSAULT") {
        return 25;
    }
    if (role == "RECON") {
        return 20;
    }
    return 30;
}

Unit makeUnit(const string &eid, const string &role, i64 hp, i64 atk) {
    Unit unit;
    if (role != "ASSAULT" && role != "RECON" && role != "SUPPORT") {
        return Unit{};
    }
    if (hp < 1 || hp > 1000 || atk < 1 || atk > 500) {
        return Unit{};
    }
    unit.eid = eid;
    unit.role = role;
    unit.hp = hp;
    unit.atk = atk;
    unit.kills = 0;
    unit.status = "ACTIVE";
    return unit;
}

i64 scoreUnit(const Unit &unit) {
    return unit.hp * 2 + unit.atk * 3 + roleBonus(unit.role) + unit.kills * 10;
}

void applyDamage(Unit &unit, i64 damage) {
    unit.hp = max<i64>(0, unit.hp - damage);
    if (unit.hp == 0) {
        unit.status = "KIA";
    }
}

bool isAlive(const Unit &unit) {
    return unit.status == "ACTIVE";
}
}  // namespace engine
