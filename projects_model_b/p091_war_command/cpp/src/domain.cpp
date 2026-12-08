// Unit entity builders, posture enums, and integer battle rules.
#include "common.hpp"

namespace engine {
using namespace std;

string posture_name(Posture value) {
    switch (value) {
        case Posture::Garrison: return GARRISON;
        case Posture::Marching: return MARCHING;
        case Posture::Fortified: return FORTIFIED;
        case Posture::Engaged: return ENGAGED;
    }
    return GARRISON;
}

bool posture_valid(const string &text) {
    string lowered = lower_ascii(text);
    return lowered == GARRISON || lowered == MARCHING || lowered == FORTIFIED ||
           lowered == ENGAGED;
}

bool type_valid(const string &kind) {
    string lowered = lower_ascii(kind);
    return lowered == INFANTRY || lowered == CAVALRY || lowered == ARTILLERY;
}

Unit dom_build_unit(const string &uid, const string &kind, i64 power, i64 upkeep,
                    const string &sector) {
    Unit unit;
    unit.uid = uid;
    unit.kind = kind;
    unit.power = power;
    unit.upkeep = upkeep;
    unit.sector = sector;
    unit.status = Posture::Garrison;
    return unit;
}

i64 dom_battle_score(const Unit &unit, bool attacking) {
    i64 score = unit.power * 10000;
    if (!attacking) {
        score += 500;
        if (unit.status == Posture::Fortified) {
            score += 2000;
        }
    }
    return score;
}

void dom_after_battle(Unit &winner, const Unit &loser) {
    i64 attrition = loser.power / 2;
    winner.power = std::max<i64>(1, winner.power - attrition);
    winner.status = Posture::Engaged;
}

string dom_render_unit(const Unit &unit) {
    return "UNIT id=" + unit.uid + " type=" + unit.kind + " power=" +
           to_string(unit.power) + " upkeep=" + to_string(unit.upkeep) +
           " sector=" + unit.sector + " status=" + posture_name(unit.status);
}
}  // namespace engine
