#include "common.h"

static const char *REGISTER_ALLOWED[] = {
    "id", "category", "severity", "confidence", "source", "status"
};
static const char *UPDATE_ALLOWED[] = {"id", "field", "value"};
static const char *ID_ALLOWED[] = {"id"};
static const char *ROLLBACK_ALLOWED[] = {"steps"};

void resp_reset(Response *response) {
    response->count = 0;
}

StatusCode resp_add(Response *response, const char *line, const char **err) {
    if (response->count >= MAX_OUTPUT) {
        *err = "SYNTAX";
        return ST_INTERNAL;
    }
    snprintf(response->lines[response->count], LINE_SIZE, "%s", line);
    response->count += 1;
    return ST_OK;
}

static StatusCode command_register(Registry *registry, JournalLog *journal,
                                   const ParsedLine *line, Response *response,
                                   const char **err) {
    const char *required[] = {"id", "category", "severity", "confidence", "source"};
    if (lex_check_args(line, REGISTER_ALLOWED, 6, required, 5, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    Threat threat;
    if (dom_build(line, &threat, err) != ST_OK) {
        return ST_VALUE;
    }
    if (reg_find(registry, threat.ident) != NULL) {
        *err = "DUPLICATE";
        return ST_DUPLICATE;
    }
    if (jrn_record(journal, registry, err) != ST_OK) {
        return ST_INTERNAL;
    }
    if (reg_add(registry, &threat, err) != ST_OK) {
        return ST_DUPLICATE;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "OK REGISTER id=%s score=%" PRId64 " alert=%d",
             threat.ident, dom_score(&threat), dom_alert(&threat) ? 1 : 0);
    return resp_add(response, text, err);
}

static StatusCode command_update(Registry *registry, JournalLog *journal,
                                 const ParsedLine *line, Response *response,
                                 const char **err) {
    if (lex_check_args(line, UPDATE_ALLOWED, 3, UPDATE_ALLOWED, 3, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char ident[ID_SIZE];
    if (lex_id(lex_arg(line, "id"), ident, err) != ST_OK) {
        return ST_VALUE;
    }
    const Threat *old = reg_find(registry, ident);
    if (old == NULL) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    char field[KEY_SIZE];
    snprintf(field, sizeof(field), "%s", lex_arg(line, "field"));
    lex_lower(field);
    Threat updated;
    if (dom_update(old, field, lex_arg(line, "value"), &updated, err) != ST_OK) {
        return ST_VALUE;
    }
    if (jrn_record(journal, registry, err) != ST_OK) {
        return ST_INTERNAL;
    }
    if (reg_replace(registry, &updated, err) != ST_OK) {
        return ST_NOT_FOUND;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "OK UPDATE id=%s field=%s score=%" PRId64,
             ident, field, dom_score(&updated));
    return resp_add(response, text, err);
}

static StatusCode command_remove(Registry *registry, JournalLog *journal,
                                 const ParsedLine *line, Response *response,
                                 const char **err) {
    if (lex_check_args(line, ID_ALLOWED, 1, ID_ALLOWED, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char ident[ID_SIZE];
    if (lex_id(lex_arg(line, "id"), ident, err) != ST_OK) {
        return ST_VALUE;
    }
    if (reg_find(registry, ident) == NULL) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    if (jrn_record(journal, registry, err) != ST_OK) {
        return ST_INTERNAL;
    }
    if (reg_remove(registry, ident, err) != ST_OK) {
        return ST_NOT_FOUND;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "OK REMOVE id=%s revision=%" PRId64,
             ident, registry->revision);
    return resp_add(response, text, err);
}

static StatusCode command_inspect(Registry *registry, const ParsedLine *line,
                                  Response *response, const char **err) {
    if (lex_check_args(line, ID_ALLOWED, 1, ID_ALLOWED, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char ident[ID_SIZE];
    if (lex_id(lex_arg(line, "id"), ident, err) != ST_OK) {
        return ST_VALUE;
    }
    const Threat *threat = reg_find(registry, ident);
    if (threat == NULL) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    char row[LINE_SIZE];
    char text[LINE_SIZE];
    dom_row(threat, row, sizeof(row));
    snprintf(text, sizeof(text), "RECORD %s revision=%" PRId64, row, registry->revision);
    return resp_add(response, text, err);
}

static StatusCode command_filter(Registry *registry, const ParsedLine *line, Response *response,
                                 const char **err) {
    Threat **rows = NULL;
    int count = 0;
    if (srch_filter(registry, line, &rows, &count, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "COUNT %d", count);
    StatusCode status = resp_add(response, text, err);
    for (int index = 0; status == ST_OK && index < count; index += 1) {
        char row[LINE_SIZE];
        dom_row(rows[index], row, sizeof(row));
        snprintf(text, sizeof(text), "ROW %s", row);
        status = resp_add(response, text, err);
    }
    free(rows);
    return status;
}

static StatusCode command_leaderboard(Registry *registry, const ParsedLine *line,
                                      Response *response, const char **err) {
    Threat **rows = NULL;
    int count = 0;
    int64_t limit = 0;
    if (srch_leaderboard(registry, line, &rows, &count, &limit, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "LEADERBOARD %" PRId64, limit);
    StatusCode status = resp_add(response, text, err);
    for (int index = 0; status == ST_OK && index < count; index += 1) {
        snprintf(text, sizeof(text), "RANK %d id=%s score=%" PRId64,
                 index + 1, rows[index]->ident, dom_score(rows[index]));
        status = resp_add(response, text, err);
    }
    free(rows);
    return status;
}

static StatusCode command_report(Registry *registry, Response *response, const char **err) {
    char text[LINE_SIZE];
    met_render_report(registry, text, sizeof(text));
    return resp_add(response, text, err);
}

static StatusCode command_rollback(Registry *registry, JournalLog *journal,
                                   const ParsedLine *line, Response *response,
                                   const char **err) {
    if (lex_check_args(line, ROLLBACK_ALLOWED, 1, ROLLBACK_ALLOWED, 1, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    if (lex_int(lex_arg(line, "steps"), 0, 1000, &steps, err) != ST_OK) {
        return ST_VALUE;
    }
    if (jrn_rollback(journal, registry, steps, err) != ST_OK) {
        return ST_ROLLBACK_RANGE;
    }
    char text[LINE_SIZE];
    snprintf(text, sizeof(text), "OK ROLLBACK restored=%" PRId64 " revision=%" PRId64,
             steps, registry->revision);
    return resp_add(response, text, err);
}

StatusCode ops_dispatch(Registry *registry, JournalLog *journal, const ParsedLine *line,
                        Response *response, const char **err) {
    if (strcmp(line->command, "REGISTER") == 0) {
        return command_register(registry, journal, line, response, err);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return command_update(registry, journal, line, response, err);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return command_remove(registry, journal, line, response, err);
    }
    if (strcmp(line->command, "INSPECT") == 0) {
        return command_inspect(registry, line, response, err);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return command_filter(registry, line, response, err);
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        return command_leaderboard(registry, line, response, err);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return command_report(registry, response, err);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return command_rollback(registry, journal, line, response, err);
    }
    *err = "SYNTAX";
    return ST_SYNTAX;
}
