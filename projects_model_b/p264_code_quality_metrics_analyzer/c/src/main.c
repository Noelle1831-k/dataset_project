#include "common.h"

static void emit_status(StatusCode status) {
    printf("%s\n", ops_status_text(status));
}

static int fetch_i64(const ParsedLine *line, const char *key, int64_t *value) {
    const char *text = lex_arg(line, key);
    return text != NULL && lex_parse_i64(text, value);
}

static void handle_register(const ParsedLine *line, Registry *registry, Journal *journal) {
    const char *keys[] = {"id", "complexity", "duplication", "coverage", "style"};
    const char *id = lex_arg(line, "id");
    if (!lex_exact_keys(line, keys, 5) || !lex_valid_id(id)) {
        emit_status(ST_BAD_ARG);
        return;
    }
    int64_t values[DOM_FIELD_COUNT];
    for (int index = 0; index < DOM_FIELD_COUNT; ++index) {
        const char *field = dom_field_name(index);
        if (!fetch_i64(line, field, &values[index]) || !dom_in_bounds(field, values[index])) {
            emit_status(ST_BAD_VALUE);
            return;
        }
    }
    Project project;
    dom_build_project(&project, id, values);
    StatusCode status = ops_register(registry, journal, &project);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    char output[OUT_LINE_MAX];
    met_mutation_line(output, sizeof(output), "REGISTER", &project, "", 0, 0);
    printf("%s\n", output);
}

static void handle_update(const ParsedLine *line, Registry *registry, Journal *journal) {
    const char *keys[] = {"id", "field", "value"};
    const char *id = lex_arg(line, "id");
    const char *field = lex_arg(line, "field");
    if (!lex_exact_keys(line, keys, 3) || !lex_valid_id(id) || dom_field_index(field) < 0) {
        emit_status(ST_BAD_ARG);
        return;
    }
    int64_t value = 0;
    if (!fetch_i64(line, "value", &value) || !dom_in_bounds(field, value)) {
        emit_status(ST_BAD_VALUE);
        return;
    }
    StatusCode status = ops_update(registry, journal, id, field, value);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    Project *project = reg_find(registry, id);
    char output[OUT_LINE_MAX];
    met_mutation_line(output, sizeof(output), "UPDATE", project, field, value, 1);
    printf("%s\n", output);
}

static void handle_remove(const ParsedLine *line, Registry *registry, Journal *journal) {
    const char *keys[] = {"id"};
    const char *id = lex_arg(line, "id");
    if (!lex_exact_keys(line, keys, 1) || !lex_valid_id(id)) {
        emit_status(ST_BAD_ARG);
        return;
    }
    StatusCode status = ops_remove(registry, journal, id);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    printf("OK REMOVE id=%s\n", id);
}

static void handle_report(const ParsedLine *line, Registry *registry) {
    const char *keys[] = {"id"};
    const char *id = lex_arg(line, "id");
    if (!lex_exact_keys(line, keys, 1) || !lex_valid_id(id)) {
        emit_status(ST_BAD_ARG);
        return;
    }
    Project *project = reg_find(registry, id);
    if (project == NULL) {
        emit_status(ST_NOT_FOUND);
        return;
    }
    char output[OUT_LINE_MAX];
    met_report_line(output, sizeof(output), project);
    printf("%s\n", output);
}

static void handle_filter(const ParsedLine *line, Registry *registry) {
    const char *keys[] = {"field", "min", "max"};
    const char *field = lex_arg(line, "field");
    if (!lex_exact_keys(line, keys, 3) || dom_field_index(field) < 0) {
        emit_status(ST_BAD_ARG);
        return;
    }
    int64_t minimum = 0;
    int64_t maximum = 0;
    if (!fetch_i64(line, "min", &minimum) || !fetch_i64(line, "max", &maximum) ||
        minimum > maximum) {
        emit_status(ST_BAD_VALUE);
        return;
    }
    Project *rows = NULL;
    size_t matched = srch_filter(registry->items, registry->len, field, minimum, maximum, &rows);
    printf("FILTER count=%zu\n", matched);
    for (size_t index = 0; index < matched; ++index) {
        char output[OUT_LINE_MAX];
        met_project_line(output, sizeof(output), &rows[index]);
        printf("%s\n", output);
    }
    free(rows);
}

static void handle_leaderboard(const ParsedLine *line, Registry *registry) {
    const char *keys[] = {"k"};
    if (!lex_exact_keys(line, keys, 1)) {
        emit_status(ST_BAD_ARG);
        return;
    }
    int64_t count = 0;
    if (!fetch_i64(line, "k", &count) || count < 1 || count > 1000) {
        emit_status(ST_BAD_VALUE);
        return;
    }
    Project *rows = NULL;
    size_t selected = srch_leaderboard(registry->items, registry->len, (int)count, &rows);
    printf("LEADERBOARD count=%zu\n", selected);
    for (size_t index = 0; index < selected; ++index) {
        char output[OUT_LINE_MAX];
        met_rank_line(output, sizeof(output), (int)index + 1, &rows[index]);
        printf("%s\n", output);
    }
    free(rows);
}

static void handle_rollback(const ParsedLine *line, Registry *registry, Journal *journal) {
    const char *keys[] = {"steps"};
    if (!lex_exact_keys(line, keys, 1)) {
        emit_status(ST_BAD_ARG);
        return;
    }
    int64_t steps = 0;
    if (!fetch_i64(line, "steps", &steps) || steps < 1 || steps > 1000) {
        emit_status(ST_BAD_VALUE);
        return;
    }
    int applied = 0;
    StatusCode status = ops_rollback(registry, journal, (int)steps, &applied);
    if (status != ST_OK) {
        emit_status(status);
        return;
    }
    char output[OUT_LINE_MAX];
    met_rollback_line(output, sizeof(output), applied, jrn_depth(journal));
    printf("%s\n", output);
}

static void route(const ParsedLine *line, Registry *registry, Journal *journal) {
    if (strcmp(line->command, "REGISTER") == 0) {
        handle_register(line, registry, journal);
    } else if (strcmp(line->command, "UPDATE") == 0) {
        handle_update(line, registry, journal);
    } else if (strcmp(line->command, "REMOVE") == 0) {
        handle_remove(line, registry, journal);
    } else if (strcmp(line->command, "REPORT") == 0) {
        handle_report(line, registry);
    } else if (strcmp(line->command, "FILTER") == 0) {
        handle_filter(line, registry);
    } else if (strcmp(line->command, "LEADERBOARD") == 0) {
        handle_leaderboard(line, registry);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        handle_rollback(line, registry, journal);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line;
        if (!lex_parse_line(raw, &line)) {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        if (line.error) {
            printf("ERR BAD_ARGS\n");
            continue;
        }
        route(&line, &registry, &journal);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
