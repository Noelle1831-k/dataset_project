#include "common.hpp"
using namespace std;
using namespace engine;

static bool valid_catalog_fields(i64 level, i64 reps, i64 hold, i64 impact) {
    if (level < 1 || level > 5 || reps < 1 || reps > 50) return false;
    if (hold < 0 || hold > 60 || impact < 0 || impact > 100) return false;
    return true;
}

bool engine::build_exercise(const string& ex_id, const string& name,
        const string& condition, i64 level, i64 reps, i64 hold, i64 impact,
        Exercise& out) {
    if (ex_id.empty() || condition.empty()) return false;
    if (!valid_catalog_fields(level, reps, hold, impact)) return false;
    out.ex_id = ex_id;
    out.name = name.empty() ? ex_id : name;
    out.condition = condition;
    out.level = level;
    out.reps = reps;
    out.hold = hold;
    out.impact = impact;
    return true;
}
