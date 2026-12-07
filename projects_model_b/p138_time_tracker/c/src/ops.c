#include "common.h"

static StatusCode ops_fail(StatusCode status, char *out, size_t cap) {
    snprintf(out, cap, "ERR %s\n", met_error_tag(status));
    return status;
}

static void ops_append(char *out, size_t cap, size_t *used, const char *line) {
    size_t length = strlen(line);
    if (*used + length + 1 < cap) {
        memcpy(out + *used, line, length);
        *used += length;
        out[*used] = '\n';
        ++*used;
        out[*used] = '\0';
    }
}

StatusCode ops_register(OpsEngine *engine, const LexLine *line, char *out,
                        size_t cap) {
    if (line->count != 6) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    const char *id = line->tokens[1];
    const char *name = line->tokens[2];
    const char *category = line->tokens[3];
    int64_t budget = 0;
    int64_t alert_at = 0;
    if (!lex_valid_id(id) || !lex_valid_name(name) ||
        !lex_valid_category(category)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    if (!lex_parse_i64(line->tokens[4], MAX_BUDGET, &budget) ||
        !lex_parse_i64(line->tokens[5], MAX_BUDGET, &alert_at)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    if (budget < 1 || alert_at > budget) {
        return ops_fail(ST_RANGE, out, cap);
    }
    if (reg_find(engine->reg, id) != NULL) {
        return ops_fail(ST_DUPLICATE, out, cap);
    }
    if (reg_count(engine->reg) >= MAX_TASKS) {
        return ops_fail(ST_RANGE, out, cap);
    }
    if (!dom_valid_registration(id, name, category, budget, alert_at)) {
        return ops_fail(ST_RANGE, out, cap);
    }
    if (!jrn_record(engine->jrn, engine->reg)) {
        return ops_fail(ST_RANGE, out, cap);
    }
    Task task;
    dom_init_task(&task, id, name, category, budget, alert_at);
    (void)reg_add(engine->reg, &task);
    snprintf(out, cap, "OK REGISTER %s\n", id);
    return ST_OK;
}

StatusCode ops_start(OpsEngine *engine, const LexLine *line, char *out,
                     size_t cap) {
    if (line->count != 3) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    int64_t minute = 0;
    if (!lex_valid_id(line->tokens[1]) ||
        !lex_parse_i64(line->tokens[2], MAX_MINUTE, &minute)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    Task *task = reg_find(engine->reg, line->tokens[1]);
    if (task == NULL) {
        return ops_fail(ST_NOT_FOUND, out, cap);
    }
    if (task->running) {
        return ops_fail(ST_STATE, out, cap);
    }
    if (!jrn_record(engine->jrn, engine->reg)) {
        return ops_fail(ST_RANGE, out, cap);
    }
    task->running = true;
    task->started = minute;
    snprintf(out, cap, "OK START %s %" PRId64 "\n", task->id, minute);
    return ST_OK;
}

StatusCode ops_stop(OpsEngine *engine, const LexLine *line, char *out,
                    size_t cap) {
    if (line->count != 3) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    int64_t minute = 0;
    if (!lex_valid_id(line->tokens[1]) ||
        !lex_parse_i64(line->tokens[2], MAX_MINUTE, &minute)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    Task *task = reg_find(engine->reg, line->tokens[1]);
    if (task == NULL) {
        return ops_fail(ST_NOT_FOUND, out, cap);
    }
    if (!task->running) {
        return ops_fail(ST_STATE, out, cap);
    }
    if (minute < task->started) {
        return ops_fail(ST_RANGE, out, cap);
    }
    int64_t elapsed = minute - task->started;
    if (!jrn_record(engine->jrn, engine->reg)) {
        return ops_fail(ST_RANGE, out, cap);
    }
    task->actual += elapsed;
    ++task->sessions;
    task->running = false;
    task->started = -1;
    snprintf(out, cap, "OK STOP %s %" PRId64 " %" PRId64 "\n",
             task->id, elapsed, task->actual);
    return ST_OK;
}

StatusCode ops_remove(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap) {
    if (line->count != 2) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    if (!lex_valid_id(line->tokens[1])) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    if (reg_find(engine->reg, line->tokens[1]) == NULL) {
        return ops_fail(ST_NOT_FOUND, out, cap);
    }
    if (!jrn_record(engine->jrn, engine->reg)) {
        return ops_fail(ST_RANGE, out, cap);
    }
    (void)reg_remove(engine->reg, line->tokens[1]);
    snprintf(out, cap, "OK REMOVE %s\n", line->tokens[1]);
    return ST_OK;
}

StatusCode ops_rollback(OpsEngine *engine, const LexLine *line, char *out,
                        size_t cap) {
    if (line->count != 2) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    int64_t requested = 0;
    if (!lex_parse_i64(line->tokens[1], MAX_ROLLBACK, &requested)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    RewindResult result;
    jrn_rewind(engine->jrn, (int)requested, &result);
    if (result.has_target) {
        reg_restore(engine->reg, result.target, result.target_count);
        free(result.target);
    }
    snprintf(out, cap, "OK ROLLBACK %" PRId64 " %d\n",
             requested, result.applied);
    return ST_OK;
}

StatusCode ops_report(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap) {
    if (line->count != 2) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    const char *selector = line->tokens[1];
    if (strcmp(selector, "ALL") == 0) {
        met_summary_line(engine->reg, out, cap);
        size_t length = strlen(out);
        if (length + 1 < cap) {
            out[length] = '\n';
            out[length + 1] = '\0';
        }
        return ST_OK;
    }
    if (!lex_valid_id(selector)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    Task *task = reg_find(engine->reg, selector);
    if (task == NULL) {
        return ops_fail(ST_NOT_FOUND, out, cap);
    }
    met_report_line(task, out, cap);
    size_t length = strlen(out);
    if (length + 1 < cap) {
        out[length] = '\n';
        out[length + 1] = '\0';
    }
    return ST_OK;
}

StatusCode ops_leaderboard(OpsEngine *engine, const LexLine *line, char *out,
                           size_t cap) {
    if (line->count != 3) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    const char *selector = line->tokens[1];
    if (strcmp(selector, "ALL") != 0 && !lex_valid_category(selector)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    int64_t limit = 0;
    if (!lex_parse_i64(line->tokens[2], MAX_LEADERBOARD, &limit)) {
        return ops_fail(ST_BAD_ARG, out, cap);
    }
    Task *eligible[MAX_TASKS];
    Task *ranked[MAX_TASKS];
    int eligible_count = 0;
    int ranked_count = 0;
    srch_filter(engine->reg, selector, eligible, &eligible_count);
    srch_top(eligible, eligible_count, (int)limit, ranked, &ranked_count);
    out[0] = '\0';
    size_t used = 0;
    char text[160];
    met_header_line(selector, ranked_count, text, sizeof(text));
    ops_append(out, cap, &used, text);
    for (int i = 0; i < ranked_count; ++i) {
        met_rank_line(i + 1, ranked[i], text, sizeof(text));
        ops_append(out, cap, &used, text);
    }
    return ST_OK;
}

StatusCode ops_handle(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap) {
    const char *command = line->tokens[0];
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, line, out, cap);
    }
    if (strcmp(command, "START") == 0) {
        return ops_start(engine, line, out, cap);
    }
    if (strcmp(command, "STOP") == 0) {
        return ops_stop(engine, line, out, cap);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, line, out, cap);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line, out, cap);
    }
    if (strcmp(command, "REPORT") == 0) {
        return ops_report(engine, line, out, cap);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, line, out, cap);
    }
    return ops_fail(ST_UNKNOWN, out, cap);
}
