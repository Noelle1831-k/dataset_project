#include "common.h"

static const char *const GOALS[] = {"strength", "endurance", "weight_loss", "mobility"};
static const char *const EQUIPMENTS[] = {"bodyweight", "basic", "gym"};
static const char *const PROFILE[] = {"level", "goal", "days", "minutes", "equipment", "adherence"};

static void emit_error(LineSink *sink, const char *code) {
    linebuf_add(sink, "ERR %s", code);
}

static bool allowed_keys(const ParsedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->n_args; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) found = true;
        }
        if (!found) return false;
    }
    return true;
}

static bool required_key(const ParsedLine *line, const char *key) {
    return lex_arg(line, key) != NULL;
}

static bool profile_decode(const ParsedLine *line, int *level, int *days, int *minutes,
                           char *goal, char *equipment) {
    int64_t value = 0;
    if (!lex_parse_int(lex_arg(line, "level"), 1, 5, &value)) return false;
    *level = (int)value;
    if (!lex_parse_int(lex_arg(line, "minutes"), 20, 120, &value)) return false;
    *minutes = (int)value;
    if (!lex_parse_int(lex_arg(line, "days"), 2, 7, &value)) return false;
    *days = (int)value;
    if (!lex_choice(lex_arg(line, "goal"), GOALS, 4, goal, 32)) return false;
    if (!lex_choice(lex_arg(line, "equipment"), EQUIPMENTS, 3, equipment, 16)) return false;
    return true;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->repo);
    engine->journal = jrn_create();
}

void ops_free(OperationEngine *engine) {
    jrn_destroy(engine->journal);
    engine->journal = NULL;
}

static void op_register(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"user", "level", "goal", "days", "minutes",
                                   "equipment", "adherence"};
    if (!allowed_keys(line, allowed, 7)) return emit_error(sink, "FIELD");
    const char *id = lex_arg(line, "user");
    if (id == NULL || !required_key(line, "level") || !required_key(line, "goal") ||
        !required_key(line, "days") || !required_key(line, "minutes") ||
        !required_key(line, "equipment")) return emit_error(sink, "VALUE");
    if (!lex_valid_id(id)) return emit_error(sink, "VALUE");
    int level = 0, days = 0, minutes = 0;
    char goal[32], equipment[16];
    if (!profile_decode(line, &level, &days, &minutes, goal, equipment)) {
        return emit_error(sink, "VALUE");
    }
    int64_t adherence = 0;
    const char *raw = lex_arg(line, "adherence");
    if (!lex_parse_int(raw == NULL ? "0" : raw, 0, 100, &adherence)) {
        return emit_error(sink, "VALUE");
    }
    if (reg_has(&engine->repo, id)) return emit_error(sink, "EXISTS");
    if (engine->repo.n_users >= MAX_USERS) return emit_error(sink, "RANGE");
    jrn_record(engine->journal, &engine->repo);
    User user;
    dom_build_user(&user, id, level, goal, days, minutes, equipment, (int)adherence);
    reg_add(&engine->repo, &user);
    linebuf_add(sink, "OK REGISTERED %s", id);
}

static void op_update(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    const char *allowed[7] = {"user", "level", "goal", "days", "minutes", "equipment", "adherence"};
    if (!allowed_keys(line, allowed, 7)) return emit_error(sink, "FIELD");
    if (line->n_args < 2) return emit_error(sink, "VALUE");
    const char *id = lex_arg(line, "user");
    if (!lex_valid_id(id)) return emit_error(sink, "VALUE");
    User *user = reg_get(&engine->repo, id);
    if (user == NULL) return emit_error(sink, "NOT_FOUND");

    int64_t level = user->level, days = user->days, minutes = user->minutes;
    int64_t adherence = user->adherence;
    char goal[32], equipment[16];
    snprintf(goal, sizeof(goal), "%s", user->goal);
    snprintf(equipment, sizeof(equipment), "%s", user->equipment);
    bool has_level = false, has_days = false, has_minutes = false;
    bool has_adherence = false, has_goal = false, has_equipment = false;
    int parsed = 0;
    for (int i = 0; i < 6; ++i) {
        const char *raw = lex_arg(line, PROFILE[i]);
        if (raw == NULL) continue;
        if (strcmp(PROFILE[i], "level") == 0) {
            if (!lex_parse_int(raw, 1, 5, &level)) return emit_error(sink, "VALUE");
            has_level = true;
        } else if (strcmp(PROFILE[i], "days") == 0) {
            if (!lex_parse_int(raw, 2, 7, &days)) return emit_error(sink, "VALUE");
            has_days = true;
        } else if (strcmp(PROFILE[i], "minutes") == 0) {
            if (!lex_parse_int(raw, 20, 120, &minutes)) return emit_error(sink, "VALUE");
            has_minutes = true;
        } else if (strcmp(PROFILE[i], "adherence") == 0) {
            if (!lex_parse_int(raw, 0, 100, &adherence)) return emit_error(sink, "VALUE");
            has_adherence = true;
        } else if (strcmp(PROFILE[i], "goal") == 0) {
            if (!lex_choice(raw, GOALS, 4, goal, sizeof(goal))) return emit_error(sink, "VALUE");
            has_goal = true;
        } else {
            if (!lex_choice(raw, EQUIPMENTS, 3, equipment, sizeof(equipment))) return emit_error(sink, "VALUE");
            has_equipment = true;
        }
        parsed++;
    }
    jrn_record(engine->journal, &engine->repo);
    if (has_level) user->level = (int)level;
    if (has_days) user->days = (int)days;
    if (has_minutes) user->minutes = (int)minutes;
    if (has_adherence) user->adherence = (int)adherence;
    if (has_goal) snprintf(user->goal, sizeof(user->goal), "%s", goal);
    if (has_equipment) snprintf(user->equipment, sizeof(user->equipment), "%s", equipment);
    if (has_level || has_days || has_minutes || has_goal || has_equipment) user->revision++;
    linebuf_add(sink, "OK UPDATED %s fields=%d", id, parsed);
}

static void op_remove(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"user"};
    if (!allowed_keys(line, allowed, 1)) return emit_error(sink, "FIELD");
    const char *id = lex_arg(line, "user");
    if (!lex_valid_id(id)) return emit_error(sink, "VALUE");
    if (!reg_has(&engine->repo, id)) return emit_error(sink, "NOT_FOUND");
    jrn_record(engine->journal, &engine->repo);
    reg_remove(&engine->repo, id);
    linebuf_add(sink, "OK REMOVED %s", id);
}

static void op_generate(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"user"};
    if (!allowed_keys(line, allowed, 1)) return emit_error(sink, "FIELD");
    const char *id = lex_arg(line, "user");
    if (!lex_valid_id(id)) return emit_error(sink, "VALUE");
    User *user = reg_get(&engine->repo, id);
    if (user == NULL) return emit_error(sink, "NOT_FOUND");
    char plan_id[8];
    snprintf(plan_id, sizeof(plan_id), "P%04d", engine->repo.next_plan);
    Plan plan;
    if (dom_build_plan(user, plan_id, &plan) != ST_OK) return emit_error(sink, "EMPTY");
    jrn_record(engine->journal, &engine->repo);
    engine->repo.next_plan++;
    user->plan = plan;
    linebuf_add(sink, "OK PLAN %s user=%s sessions=%d rest=%d weekly=%d load=%" PRId64,
                plan.plan_id, id, plan.n_sessions, plan.rest_days, plan.weekly_minutes,
                plan.total_load);
    for (int i = 0; i < plan.n_sessions; ++i) {
        linebuf_add(sink, "DAY %d min=%d load=%" PRId64 " %s",
                    plan.sessions[i].day, plan.sessions[i].minutes,
                    plan.sessions[i].load, plan.sessions[i].routine);
    }
}

static void op_rollback(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    const char *const allowed[] = {"steps"};
    if (!allowed_keys(line, allowed, 1)) return emit_error(sink, "FIELD");
    int64_t steps = 1;
    const char *raw = lex_arg(line, "steps");
    if (!lex_parse_int(raw == NULL ? "1" : raw, 1, 20, &steps)) {
        return emit_error(sink, "VALUE");
    }
    int applied = jrn_rollback(engine->journal, &engine->repo, (int)steps);
    if (applied < 0) return emit_error(sink, "RANGE");
    linebuf_add(sink, "OK ROLLBACK steps=%d users=%d", applied, reg_count(&engine->repo));
}

void ops_execute(OperationEngine *engine, const ParsedLine *line, LineSink *sink) {
    if (strcmp(line->command, "REGISTER") == 0) op_register(engine, line, sink);
    else if (strcmp(line->command, "UPDATE") == 0) op_update(engine, line, sink);
    else if (strcmp(line->command, "REMOVE") == 0) op_remove(engine, line, sink);
    else if (strcmp(line->command, "GENERATE") == 0) op_generate(engine, line, sink);
    else if (strcmp(line->command, "FILTER") == 0) srch_filter(&engine->repo, line, sink);
    else if (strcmp(line->command, "LEADERBOARD") == 0) srch_leaderboard(&engine->repo, line, sink);
    else if (strcmp(line->command, "REPORT") == 0) met_report(&engine->repo, line, sink);
    else if (strcmp(line->command, "ROLLBACK") == 0) op_rollback(engine, line, sink);
    else emit_error(sink, "UNKNOWN");
}
