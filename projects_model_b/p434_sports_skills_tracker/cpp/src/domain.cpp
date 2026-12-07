#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::valid_level(i64 value) {
    return value >= 1 && value <= 5;
}

bool engine::valid_target(i64 value) {
    return value >= 1 && value <= 100000;
}

bool engine::build_skill(const string &sid, const string &name, const string &sport,
                         i64 level, i64 target, Skill &out) {
    if (!valid_atom(sid) || !valid_atom(name) || !valid_atom(sport)) return false;
    if (!valid_level(level) || !valid_target(target)) return false;
    Skill record;
    record.sid = sid;
    record.name = name;
    record.sport = sport;
    record.level = level;
    record.target = target;
    record.reps = 0;
    record.sessions = 0;
    record.best = 0;
    record.last = 0;
    out = record;
    return true;
}
