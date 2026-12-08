#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::clampStat(i64 value) {
    if (value < 0) return 0;
    if (value > MAX_STAT) return MAX_STAT;
    return value;
}

i64 Pet::total() const {
    return power + speed + bond;
}

i64 Pet::skill(int code) const {
    if (code == 0) return power;
    if (code == 1) return speed;
    return bond;
}

Pet Pet::withSkill(int code, i64 value) const {
    i64 p = power;
    i64 s = speed;
    i64 b = bond;
    if (code == 0) p = clampStat(value);
    if (code == 1) s = clampStat(value);
    if (code == 2) b = clampStat(value);
    return Pet(id, species, p, s, b);
}

const char* engine::skillName(int code) {
    if (code == 0) return "power";
    if (code == 1) return "speed";
    if (code == 2) return "bond";
    return "-";
}
