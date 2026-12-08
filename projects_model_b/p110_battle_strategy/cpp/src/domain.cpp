#include "common.hpp"

namespace engine {

using namespace std;

struct Matchup {
    const char *attacker;
    const char *defender;
    i64 multiplier;
};

i64 matchupMultiplier(const string &attackerCls, const string &defenderCls) {
    if (attackerCls == defenderCls) {
        return 100;
    }
    static const Matchup table[] = {
        {"INF", "ART", 130},
        {"ART", "CAV", 130},
        {"CAV", "INF", 130},
    };
    for (const Matchup &row : table) {
        if (attackerCls == row.attacker && defenderCls == row.defender) {
            return row.multiplier;
        }
    }
    return 80;
}

Unit buildUnit(int seq, const vector<Field> &fields) {
    const char *required[] = {"side", "cls", "str", "morale", "zone"};
    for (const char *key : required) {
        bool present = false;
        for (const Field &field : fields) {
            if (field.key == key) {
                present = true;
                break;
            }
        }
        if (!present) {
            throw EngineError("SYNTAX");
        }
    }
    const vector<string> sides = {"BLUE", "RED"};
    const vector<string> classes = {"INF", "CAV", "ART"};
    Unit unit;
    unit.side = decodeEnum(requireField(fields, "side"), sides);
    unit.cls = decodeEnum(requireField(fields, "cls"), classes);
    unit.strength = decodeInt(requireField(fields, "str"), STR_MIN, STR_MAX);
    unit.morale = decodeInt(requireField(fields, "morale"), 0, MORALE_MAX);
    unit.zone = static_cast<int>(decodeInt(requireField(fields, "zone"), 1, MAX_ZONES));
    unit.seq = seq;
    unit.uid = "U" + to_string(seq);
    unit.active = true;
    return unit;
}

string renderUnit(const Unit &unit) {
    return "UNIT id=" + unit.uid + " side=" + unit.side + " cls=" + unit.cls
        + " str=" + to_string(unit.strength) + " morale=" + to_string(unit.morale)
        + " zone=" + to_string(unit.zone);
}

}  // namespace engine
