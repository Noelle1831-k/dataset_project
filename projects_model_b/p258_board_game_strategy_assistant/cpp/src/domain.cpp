#include "common.hpp"

using namespace std;

namespace engine::dom {
Unit makeUnit(const string& uid, char faction, i64 x, i64 y,
              i64 power, i64 supply) {
    if (faction != 'A' && faction != 'B') {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    if (x < kBoardMin || x > kBoardMax || y < kBoardMin || y > kBoardMax) {
        throw CliError{Status::BadArg, "BOUNDS"};
    }
    if (power < kPowerMin || power > kPowerMax) {
        throw CliError{Status::BadArg, "BOUNDS"};
    }
    if (supply < kSupplyMin || supply > kSupplyMax) {
        throw CliError{Status::BadArg, "BOUNDS"};
    }
    Unit unit;
    unit.uid = uid;
    unit.faction = faction;
    unit.x = x;
    unit.y = y;
    unit.power = power;
    unit.supply = supply;
    unit.status = UnitStatus::Active;
    return unit;
}

bool canAct(const Unit& unit) {
    return unit.status == UnitStatus::Active;
}

UnitStatus statusForPower(i64 power) {
    return power > 0 ? UnitStatus::Active : UnitStatus::Routed;
}

const char* statusName(UnitStatus status) {
    return status == UnitStatus::Active ? "ACTIVE" : "ROUTED";
}

string unitLine(const Unit& unit) {
    return "UNIT id=" + unit.uid +
        " faction=" + string(1, unit.faction) +
        " x=" + to_string(unit.x) +
        " y=" + to_string(unit.y) +
        " power=" + to_string(unit.power) +
        " supply=" + to_string(unit.supply) +
        " status=" + statusName(unit.status);
}
}
