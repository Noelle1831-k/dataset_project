#include "../src/common.hpp"
using namespace std;
namespace engine {

static i64 roleBase(const string& role) {
    if (role == "FIGHTER") return 100;
    if (role == "INTERCEPTOR") return 90;
    return 70;
}

static i64 roleDefense(const string& role) {
    if (role == "FIGHTER") return 2;
    if (role == "INTERCEPTOR") return 3;
    return 1;
}

bool buildUnit(const string& ident, const string& role, i64 hp, i64 fuel, i64 ammo, Unit& out) {
    if (hp < 1 || hp > 120 || fuel < 0 || fuel > 100 || ammo < 0 || ammo > 40) return false;
    out = Unit{ident, role, hp <= 30 ? "DAMAGED" : "ACTIVE", hp, fuel, ammo, 0, 0};
    return true;
}

void refreshStatus(Unit& unit) {
    if (unit.hp <= 0) {
        unit.hp = 0;
        unit.status = "DOWN";
    } else if (unit.hp <= 30) {
        unit.status = "DAMAGED";
    } else {
        unit.status = "ACTIVE";
    }
}

i64 engageEffect(Unit& unit, i64 threat) {
    unit.fuel -= threat;
    unit.ammo -= 2;
    unit.hp -= max<i64>(1, 4 * threat - roleDefense(unit.role));
    refreshStatus(unit);
    i64 gain = roleBase(unit.role) + 25 * threat + 2 * (unit.hp / 10);
    unit.score += gain;
    unit.sorties += 1;
    return gain;
}

void supplyEffect(Unit& unit, i64 fuel, i64 ammo) {
    unit.fuel = min<i64>(100, unit.fuel + fuel);
    unit.ammo = min<i64>(40, unit.ammo + ammo);
}
}
