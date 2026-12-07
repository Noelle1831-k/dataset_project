#include "common.h"

StatusCode ops_register(OperationEngine *engine, const Args *args, Lines *lines) {
    const char *raw_id = args_get(args, "id");
    const char *raw_name = args_get(args, "name");
    const char *raw_focus = args_get(args, "focus");
    int focus;
    User user;
    StatusCode status = ST_OK;
    if (raw_id == NULL || raw_name == NULL || raw_focus == NULL) return ST_ARGS;
    if (!lex_id(raw_id) || !lex_name(raw_name)) return ST_VALUE;
    focus = dom_skill_index(raw_focus);
    if (focus < 0) return ST_VALUE;
    if (reg_has(engine->registry, raw_id)) return ST_EXISTS;
    if (reg_count(engine->registry) >= MAX_USERS) return ST_LIMIT;
    jrn_capture(engine->journal, engine->registry);
    dom_create_user(&user, raw_id, raw_name, focus);
    if (reg_add(engine->registry, &user) != ST_OK) return ST_LIMIT;
    out_addf(lines, "OK REGISTER %s", raw_id);
    return status;
}

StatusCode ops_practice(OperationEngine *engine, const Args *args, Lines *lines) {
    const char *raw_id = args_get(args, "id");
    const char *raw_skill = args_get(args, "skill");
    const char *raw_points = args_get(args, "points");
    int skill;
    i64 points;
    i64 total;
    User *user;
    StatusCode status = ST_OK;
    if (raw_id == NULL || raw_skill == NULL || raw_points == NULL) return ST_ARGS;
    if (!lex_id(raw_id)) return ST_VALUE;
    skill = dom_skill_index(raw_skill);
    if (skill < 0) return ST_VALUE;
    if (!lex_int(raw_points, &points, &status)) return status;
    if (points < 1 || points > 100) return ST_RANGE;
    user = reg_get(engine->registry, raw_id, &status);
    if (user == NULL) return status;
    total = dom_total_points(user);
    if (total + points > MAX_TOTAL) return ST_LIMIT;
    jrn_capture(engine->journal, engine->registry);
    user->points[skill] += points;
    out_addf(lines, "OK PRACTICE %s %s %" PRId64 " total=%" PRId64,
             raw_id, raw_skill, points, user->points[skill]);
    return ST_OK;
}

StatusCode ops_goal(OperationEngine *engine, const Args *args, Lines *lines) {
    const char *raw_id = args_get(args, "id");
    const char *raw_skill = args_get(args, "skill");
    const char *raw_target = args_get(args, "target");
    int skill;
    i64 target;
    User *user;
    StatusCode status = ST_OK;
    if (raw_id == NULL || raw_skill == NULL || raw_target == NULL) return ST_ARGS;
    if (!lex_id(raw_id)) return ST_VALUE;
    skill = dom_skill_index(raw_skill);
    if (skill < 0) return ST_VALUE;
    if (!lex_int(raw_target, &target, &status)) return status;
    if (target < 1 || target > 1000) return ST_RANGE;
    user = reg_get(engine->registry, raw_id, &status);
    if (user == NULL) return status;
    jrn_capture(engine->journal, engine->registry);
    user->goals[skill] = target;
    out_addf(lines, "OK GOAL %s %s %" PRId64, raw_id, raw_skill, target);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args, Lines *lines) {
    const char *raw_steps = args_get(args, "steps");
    i64 steps;
    i64 restored;
    StatusCode status = ST_OK;
    if (raw_steps == NULL) raw_steps = "1";
    if (!lex_int(raw_steps, &steps, &status)) return status;
    if (steps < 1 || steps > 50) return ST_RANGE;
    restored = jrn_rollback(engine->journal, engine->registry, steps, &status);
    if (status != ST_OK) return status;
    out_addf(lines, "OK ROLLBACK %" PRId64, restored);
    return ST_OK;
}
