#include "common.h"

static StatusCode check_arity(int actual, int minimum, int maximum) {
    if (actual < minimum || actual > maximum) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

static void add_line(HandleResult *result, const char *line) {
    if (result->count >= MAX_OUTPUT_LINES) {
        return;
    }
    snprintf(result->lines[result->count], MAX_OUTPUT_LINE, "%s", line);
    result->count++;
}

static void add_prefixed_record(HandleResult *result, const char *prefix,
                                const Workspace *workspace) {
    char record[MAX_OUTPUT_LINE];
    char line[MAX_OUTPUT_LINE];
    dom_render(workspace, record, sizeof(record));
    snprintf(line, sizeof(line), "%s %s", prefix, record);
    add_line(result, line);
}

StatusCode handle_line(const char *line, Registry *registry, OperationEngine *engine,
                       HandleResult *result) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int token_count = 0;
    StatusCode status = lex_tokenize(line, tokens, &token_count);
    if (status != ST_OK) {
        return status;
    }
    result->count = 0;
    result->stop = false;
    if (token_count == 0) {
        return ST_OK;
    }
    int argc = token_count - 1;
    char *command = tokens[0];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (check_arity(argc, 0, 0) != ST_OK) {
            return ST_SYNTAX;
        }
        result->stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        if (check_arity(argc, 4, 4) != ST_OK) {
            return ST_SYNTAX;
        }
        Workspace workspace;
        status = ops_register(engine, tokens[1], tokens[2], tokens[3], tokens[4], &workspace);
        if (status == ST_OK) {
            add_prefixed_record(result, "OK REGISTER", &workspace);
        }
        return status;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (check_arity(argc, 2, 5) != ST_OK) {
            return ST_SYNTAX;
        }
        if (lex_valid_identifier(tokens[1]) != ST_OK) {
            return ST_BAD_ID;
        }
        KeyValue fields[MAX_FIELDS];
        int field_count = 0;
        status = lex_parse_key_values(tokens, 2, token_count, fields, &field_count);
        if (status != ST_OK) {
            return status;
        }
        Workspace updated;
        status = ops_update(engine, tokens[1], fields, field_count, &updated);
        if (status == ST_OK) {
            add_prefixed_record(result, "OK UPDATE", &updated);
        }
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (check_arity(argc, 1, 1) != ST_OK) {
            return ST_SYNTAX;
        }
        if (lex_valid_identifier(tokens[1]) != ST_OK) {
            return ST_BAD_ID;
        }
        Workspace old;
        status = ops_remove(engine, tokens[1], &old);
        if (status == ST_OK) {
            char line_out[MAX_OUTPUT_LINE];
            snprintf(line_out, sizeof(line_out), "OK REMOVE id=%s seats=%d occupied=%d",
                     old.wid, old.seats, old.occupied);
            add_line(result, line_out);
        }
        return status;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (check_arity(argc, 0, 1) != ST_OK) {
            return ST_SYNTAX;
        }
        int64_t steps64 = 1;
        if (argc == 1 && lex_parse_int(tokens[1], 1, 1000, &steps64) != ST_OK) {
            return ST_BAD_INT;
        }
        int done = 0;
        status = ops_rollback(engine, (int)steps64, &done);
        if (status == ST_OK) {
            char line_out[MAX_OUTPUT_LINE];
            snprintf(line_out, sizeof(line_out), "OK ROLLBACK steps=%d remaining=%d",
                     done, jrn_remaining(engine->journal));
            add_line(result, line_out);
        }
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (check_arity(argc, 0, 5) != ST_OK) {
            return ST_SYNTAX;
        }
        KeyValue fields[MAX_FIELDS];
        int field_count = 0;
        status = lex_parse_key_values(tokens, 1, token_count, fields, &field_count);
        if (status != ST_OK) {
            return status;
        }
        FilterCriteria criteria;
        srch_init_criteria(&criteria);
        status = srch_validate(fields, field_count, &criteria);
        if (status != ST_OK) {
            return status;
        }
        Workspace ordered[MAX_WORKSPACES];
        Workspace selected[MAX_WORKSPACES];
        int ordered_count = reg_ordered(registry, ordered, MAX_WORKSPACES);
        int selected_count = srch_filter(ordered, ordered_count, &criteria,
                                         selected, MAX_WORKSPACES);
        char line_out[MAX_OUTPUT_LINE];
        snprintf(line_out, sizeof(line_out), "OK FILTER count=%d", selected_count);
        add_line(result, line_out);
        for (int index = 0; index < selected_count; index++) {
            char record[MAX_OUTPUT_LINE];
            dom_render(&selected[index], record, sizeof(record));
            add_line(result, record);
        }
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (check_arity(argc, 0, 0) != ST_OK) {
            return ST_SYNTAX;
        }
        if (reg_count(registry) == 0) {
            return ST_EMPTY;
        }
        Workspace ordered[MAX_WORKSPACES];
        Metrics metrics;
        int count = reg_ordered(registry, ordered, MAX_WORKSPACES);
        met_compute(ordered, count, &metrics);
        Totals totals = reg_totals(registry);
        char line_out[MAX_OUTPUT_LINE];
        met_render_report(&metrics, &totals, line_out, sizeof(line_out));
        add_line(result, line_out);
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (check_arity(argc, 0, 1) != ST_OK) {
            return ST_SYNTAX;
        }
        int64_t limit64 = 3;
        if (argc == 1 && lex_parse_int(tokens[1], 1, 100, &limit64) != ST_OK) {
            return ST_BAD_INT;
        }
        if (reg_count(registry) == 0) {
            return ST_EMPTY;
        }
        Workspace ordered[MAX_WORKSPACES];
        Workspace top[MAX_WORKSPACES];
        int count = reg_ordered(registry, ordered, MAX_WORKSPACES);
        int top_count = srch_leaderboard(ordered, count, (int)limit64, top, MAX_WORKSPACES);
        char line_out[MAX_OUTPUT_LINE];
        snprintf(line_out, sizeof(line_out), "OK LEADERBOARD count=%d", top_count);
        add_line(result, line_out);
        for (int index = 0; index < top_count; index++) {
            snprintf(line_out, sizeof(line_out),
                     "RANK rank=%d id=%s utilization_bps=%" PRId64,
                     index + 1, top[index].wid, dom_utilization_bps(&top[index]));
            add_line(result, line_out);
        }
        return ST_OK;
    }
    return ST_UNKNOWN;
}

const char *status_text(StatusCode code) {
    switch (code) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ID: return "BAD_ID";
    case ST_BAD_INT: return "BAD_INT";
    case ST_BAD_FIELD: return "BAD_FIELD";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_EMPTY: return "EMPTY";
    case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
    case ST_UNKNOWN: return "UNKNOWN_COMMAND";
    case ST_CAPACITY: return "CAPACITY";
    default: return "SYNTAX";
    }
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        HandleResult result;
        memset(&result, 0, sizeof(result));
        StatusCode status = handle_line(line, &registry, &engine, &result);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
            fflush(stdout);
            continue;
        }
        for (int index = 0; index < result.count; index++) {
            printf("%s\n", result.lines[index]);
        }
        fflush(stdout);
        if (result.stop) {
            break;
        }
    }
    return 0;
}
