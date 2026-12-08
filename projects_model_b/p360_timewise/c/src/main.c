#include "common.h"

static const char *error_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EXISTS: return "EXISTS";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "SYNTAX";
    }
}

static void print_result(StatusCode status, const char *out) {
    if (status == ST_OK) {
        printf("%s\n", out);
    } else {
        printf("ERR %s\n", error_name(status));
    }
}

static void handle_filter(OpsEngine *engine, const Line *line) {
    char status[TW_TOKEN];
    int64_t low_value = 0;
    int64_t high_value = 0;
    int64_t limit_value = 0;
    const Task *selected[100];
    char out[512];
    StatusCode code;
    if (!lex_arity(line, 4)) { printf("ERR SYNTAX\n"); return; }
    code = lex_status(line->args[0], true, status);
    if (code == ST_OK) code = lex_int(line->args[1], 1, 5, &low_value);
    if (code == ST_OK) code = lex_int(line->args[2], 1, 5, &high_value);
    if (code == ST_OK && low_value > high_value) code = ST_BAD_ARG;
    if (code == ST_OK) code = lex_int(line->args[3], 1, 100, &limit_value);
    if (code != ST_OK) { print_result(code, out); return; }
    int count = srch_filter(engine->registry, status, (int)low_value, (int)high_value,
                            (int)limit_value, selected, 100);
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; ++index) {
        met_render_task(selected[index], out, sizeof(out));
        printf("%s\n", out);
    }
}

static void handle_command(OpsEngine *engine, const Line *line) {
    char out[512];
    int64_t priority = 0;
    int64_t estimate = 0;
    int64_t minutes = 0;
    int64_t amount = 0;
    StatusCode code = ST_OK;
    if (strcmp(line->verb, "REGISTER") == 0) {
        if (!lex_arity(line, 4)) { printf("ERR SYNTAX\n"); return; }
        if (lex_name(line->args[0], TW_ID) != ST_OK ||
            lex_name(line->args[1], TW_TITLE) != ST_OK ||
            lex_int(line->args[2], 1, 5, &priority) != ST_OK ||
            lex_int(line->args[3], 1, 600, &estimate) != ST_OK) {
            printf("ERR BAD_ARG\n");
            return;
        }
        code = ops_register(engine, line->args[0], line->args[1], (int)priority, estimate,
                            out, sizeof(out));
    } else if (strcmp(line->verb, "UPDATE") == 0) {
        if (!lex_arity(line, 3)) { printf("ERR SYNTAX\n"); return; }
        if (lex_name(line->args[0], TW_ID) != ST_OK ||
            lex_int(line->args[1], 1, 5, &priority) != ST_OK ||
            lex_int(line->args[2], 1, 600, &estimate) != ST_OK) {
            printf("ERR BAD_ARG\n");
            return;
        }
        code = ops_update(engine, line->args[0], (int)priority, estimate, out, sizeof(out));
    } else if (strcmp(line->verb, "PROGRESS") == 0) {
        if (!lex_arity(line, 2)) { printf("ERR SYNTAX\n"); return; }
        if (lex_name(line->args[0], TW_ID) != ST_OK ||
            lex_int(line->args[1], 1, 1440, &minutes) != ST_OK) {
            printf("ERR BAD_ARG\n");
            return;
        }
        code = ops_progress(engine, line->args[0], minutes, out, sizeof(out));
    } else if (strcmp(line->verb, "REMOVE") == 0) {
        if (!lex_arity(line, 1)) { printf("ERR SYNTAX\n"); return; }
        if (lex_name(line->args[0], TW_ID) != ST_OK) {
            printf("ERR BAD_ARG\n");
            return;
        }
        code = ops_remove(engine, line->args[0], out, sizeof(out));
    } else if (strcmp(line->verb, "REPORT") == 0) {
        if (!lex_arity(line, 0)) { printf("ERR SYNTAX\n"); return; }
        met_render_report(engine->registry, out, sizeof(out));
    } else if (strcmp(line->verb, "ROLLBACK") == 0) {
        if (!lex_arity(line, 1)) { printf("ERR SYNTAX\n"); return; }
        if (lex_int(line->args[0], 1, 10000, &amount) != ST_OK) {
            printf("ERR BAD_ARG\n");
            return;
        }
        code = ops_rollback(engine, (int)amount, out, sizeof(out));
    } else if (strcmp(line->verb, "FILTER") == 0) {
        handle_filter(engine, line);
        return;
    } else {
        printf("ERR UNKNOWN\n");
        return;
    }
    print_result(code, out);
}

int main(void) {
    TaskRegistry registry;
    JournalLog journal;
    OpsEngine engine;
    Line line;
    char raw[1024];
    reg_init(&registry);
    if (!jrn_init(&journal)) return 0;
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        StatusCode code = lex_line(raw, &line);
        if (code == ST_EMPTY) continue;
        if (code != ST_OK) { printf("ERR SYNTAX\n"); continue; }
        if (strcmp(line.verb, "EXIT") == 0 || strcmp(line.verb, "QUIT") == 0) break;
        handle_command(&engine, &line);
    }
    jrn_free(&journal);
    return 0;
}
