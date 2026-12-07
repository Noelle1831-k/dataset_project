#include "common.h"

bool dom_valid_level(int64_t value) {
    return value >= 1 && value <= 5;
}

bool dom_valid_target(int64_t value) {
    return value >= 1 && value <= 100000;
}

StatusCode dom_build_skill(const char *sid, const char *name, const char *sport,
                           int64_t level, int64_t target, Skill *out) {
    if (!lex_valid_atom(sid) || !lex_valid_atom(name) || !lex_valid_atom(sport)) return ST_BAD_ARG;
    if (!dom_valid_level(level) || !dom_valid_target(target)) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    snprintf(out->sid, sizeof(out->sid), "%s", sid);
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->sport, sizeof(out->sport), "%s", sport);
    out->level = level;
    out->target = target;
    out->reps = 0;
    out->sessions = 0;
    out->best = 0;
    out->last = 0;
    return ST_OK;
}
