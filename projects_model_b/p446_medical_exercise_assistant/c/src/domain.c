#include "common.h"

bool dom_build_exercise(Exercise *out, const char *ex_id, const char *name,
        const char *condition, int64_t level, int64_t reps, int64_t hold,
        int64_t impact) {
    if (ex_id[0] == '\0' || condition[0] == '\0') return false;
    if (level < 1 || level > 5 || reps < 1 || reps > 50) return false;
    if (hold < 0 || hold > 60 || impact < 0 || impact > 100) return false;
    snprintf(out->ex_id, sizeof(out->ex_id), "%s", ex_id);
    snprintf(out->name, sizeof(out->name), "%s", name[0] ? name : ex_id);
    snprintf(out->condition, sizeof(out->condition), "%s", condition);
    out->level = level;
    out->reps = reps;
    out->hold = hold;
    out->impact = impact;
    return true;
}

StatusCode dom_session_status(int64_t reps, int64_t pain, int64_t adherence) {
    if (reps < 0 || pain < 0 || adherence < 0) return ST_BAD_ARG;
    if (pain >= 7 || adherence < 60) return ST_STATE;
    return ST_OK;
}
