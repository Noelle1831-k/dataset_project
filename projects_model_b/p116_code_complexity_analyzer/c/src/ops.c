#include "common.h"

static const char *WITH_ID[] = {"id", "cyclomatic", "nesting", "duplication", "loc"};

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

static void ops_error(OpsResult *result, StatusCode status) {
    result->count = 1;
    snprintf(result->lines[0], SRCH_LINE_MAX, "ERR %s", status_code(status));
}

static void ops_line(OpsResult *result, const char *text) {
    if (result->count >= SRCH_MAX_LINES) return;
    snprintf(result->lines[result->count], SRCH_LINE_MAX, "%s", text);
    result->count += 1;
}

static StatusCode ops_required_id(const ParseResult *parsed, const Field **out) {
    if (!lex_allowed(parsed, WITH_ID, 5)) return ST_BAD_ARG;
    const Field *ident = lex_find(parsed, "id");
    if (ident == NULL) return ST_BAD_ARG;
    *out = ident;
    return ST_OK;
}

static void ops_register(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    Record record;
    if (!lex_allowed(parsed, WITH_ID, 5)) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    StatusCode status = dom_build(parsed, &record);
    if (status != ST_OK) {
        ops_error(result, status);
        return;
    }
    if (!reg_insert(&engine->registry, &record)) {
        ops_error(result, ST_DUPLICATE);
        return;
    }
    Record empty;
    memset(&empty, 0, sizeof(empty));
    jrn_record(&engine->journal, "REGISTER", &empty, &record, false, true);
    char line[SRCH_LINE_MAX];
    snprintf(line, sizeof(line), "OK REGISTER id=%s score=%" PRId64 " risk=%s",
             record.ident, dom_score(&record), dom_risk(&record));
    ops_line(result, line);
}

static void ops_update(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    const Field *ident = NULL;
    StatusCode status = ops_required_id(parsed, &ident);
    if (status != ST_OK) {
        ops_error(result, status);
        return;
    }
    Record *found = reg_find(&engine->registry, ident->value);
    if (found == NULL) {
        ops_error(result, ST_NOT_FOUND);
        return;
    }
    Record before = *found;
    Record revised = before;
    int changed = 0;
    status = dom_apply(&revised, parsed, &changed);
    if (status != ST_OK) {
        ops_error(result, status);
        return;
    }
    reg_put(&engine->registry, &revised);
    jrn_record(&engine->journal, "UPDATE", &before, &revised, true, false);
    char line[SRCH_LINE_MAX];
    snprintf(line, sizeof(line),
             "OK UPDATE id=%s score=%" PRId64 " risk=%s revisions=%d",
             revised.ident, dom_score(&revised), dom_risk(&revised), revised.revisions);
    ops_line(result, line);
}

static void ops_remove(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    static const char *allowed[] = {"id"};
    if (!lex_allowed(parsed, allowed, 1)) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    const Field *ident = lex_find(parsed, "id");
    if (ident == NULL) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    Record *found = reg_find(&engine->registry, ident->value);
    if (found == NULL) {
        ops_error(result, ST_NOT_FOUND);
        return;
    }
    Record before = *found;
    reg_discard(&engine->registry, before.ident);
    jrn_record(&engine->journal, "REMOVE", &before, NULL, true, false);
    char line[SRCH_LINE_MAX];
    snprintf(line, sizeof(line), "OK REMOVE id=%s", before.ident);
    ops_line(result, line);
}

static void ops_rollback(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    static const char *allowed[] = {"steps"};
    if (!lex_allowed(parsed, allowed, 1)) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    int64_t steps = 1;
    const Field *field = lex_find(parsed, "steps");
    if (field != NULL) {
        StatusCode status = lex_int(field->value, 1, 100, &steps);
        if (status != ST_OK) {
            ops_error(result, status);
            return;
        }
    }
    int applied = 0;
    StatusCode status = jrn_rollback(&engine->journal, &engine->registry,
                                     (int)steps, &applied);
    if (status != ST_OK) {
        ops_error(result, status);
        return;
    }
    char line[SRCH_LINE_MAX];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64 " applied=%d",
             steps, applied);
    ops_line(result, line);
}

static void ops_inspect(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    static const char *allowed[] = {"id"};
    if (!lex_allowed(parsed, allowed, 1)) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    const Field *ident = lex_find(parsed, "id");
    if (ident == NULL) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    Record *found = reg_find(&engine->registry, ident->value);
    if (found == NULL) {
        ops_error(result, ST_NOT_FOUND);
        return;
    }
    char line[SRCH_LINE_MAX];
    met_inspection(line, sizeof(line), found);
    ops_line(result, line);
}

static void ops_leaderboard(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    static const char *allowed[] = {"top", "risk", "min", "max"};
    if (!lex_allowed(parsed, allowed, 4)) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    SearchOptions options = {5, false, "", false, 0, false, 0};
    const Field *field = lex_find(parsed, "top");
    if (field != NULL) {
        int64_t value = 0;
        StatusCode status = lex_int(field->value, 1, 100, &value);
        if (status != ST_OK) {
            ops_error(result, status);
            return;
        }
        options.top = (int)value;
    }
    field = lex_find(parsed, "risk");
    if (field != NULL) {
        if (strcmp(field->value, "LOW") != 0 && strcmp(field->value, "MEDIUM") != 0 &&
            strcmp(field->value, "HIGH") != 0 && strcmp(field->value, "CRITICAL") != 0) {
            ops_error(result, ST_BAD_ARG);
            return;
        }
        options.has_risk = true;
        snprintf(options.risk, sizeof(options.risk), "%s", field->value);
    }
    field = lex_find(parsed, "min");
    if (field != NULL) {
        StatusCode status = lex_int(field->value, 0, 200000, &options.min_score);
        if (status != ST_OK) {
            ops_error(result, status);
            return;
        }
        options.has_min = true;
    }
    field = lex_find(parsed, "max");
    if (field != NULL) {
        StatusCode status = lex_int(field->value, 0, 200000, &options.max_score);
        if (status != ST_OK) {
            ops_error(result, status);
            return;
        }
        options.has_max = true;
    }
    size_t total = 0;
    Record *records = reg_snapshot(&engine->registry, &total);
    size_t selected = 0;
    Record *ranked = srch_select(records, total, &options, &selected);
    free(records);
    if (selected == 0) {
        free(ranked);
        ops_error(result, ST_EMPTY);
        return;
    }
    for (size_t index = 0; index < selected; ++index) {
        char line[SRCH_LINE_MAX];
        met_rank(line, sizeof(line), (int)(index + 1), &ranked[index]);
        ops_line(result, line);
    }
    free(ranked);
}

static void ops_report(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    if (parsed->nfields != 0) {
        ops_error(result, ST_BAD_ARG);
        return;
    }
    size_t total = 0;
    Record *records = reg_snapshot(&engine->registry, &total);
    if (total == 0) {
        free(records);
        ops_error(result, ST_EMPTY);
        return;
    }
    char line[SRCH_LINE_MAX];
    met_report(line, sizeof(line), records, total);
    free(records);
    ops_line(result, line);
}

void ops_execute(Engine *engine, const ParseResult *parsed, OpsResult *result) {
    result->count = 0;
    if (strcmp(parsed->command, "REGISTER") == 0) {
        ops_register(engine, parsed, result);
    } else if (strcmp(parsed->command, "UPDATE") == 0) {
        ops_update(engine, parsed, result);
    } else if (strcmp(parsed->command, "REMOVE") == 0) {
        ops_remove(engine, parsed, result);
    } else if (strcmp(parsed->command, "ROLLBACK") == 0) {
        ops_rollback(engine, parsed, result);
    } else if (strcmp(parsed->command, "INSPECT") == 0) {
        ops_inspect(engine, parsed, result);
    } else if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        ops_leaderboard(engine, parsed, result);
    } else if (strcmp(parsed->command, "REPORT") == 0) {
        ops_report(engine, parsed, result);
    } else {
        ops_error(result, ST_UNKNOWN);
    }
}
