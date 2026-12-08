#include "common.h"

void out_init(Output *out) {
    out->count = 0;
}

StatusCode out_vadd(Output *out, const char *format, va_list args) {
    if (out->count >= MAX_OUT_LINES) {
        return ST_STATE;
    }
    vsnprintf(out->lines[out->count], OUT_LINE_LEN, format, args);
    out->count += 1;
    return ST_OK;
}

StatusCode out_add(Output *out, const char *format, ...) {
    va_list args;
    va_start(args, format);
    StatusCode status = out_vadd(out, format, args);
    va_end(args);
    return status;
}

static void trim_line(char *line) {
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        line[length - 1] = '\0';
        length -= 1;
    }
}

bool app_dispatch(const char *line, OpsEngine *engine, Output *out,
                  StatusCode *status) {
    ParsedLine parsed;
    *status = lex_parse_line(line, &parsed);
    if (*status != ST_OK) {
        return true;
    }
    if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) {
        if (parsed.count > 0) {
            *status = ST_SYNTAX;
            return true;
        }
        return false;
    }
    if (strcmp(parsed.verb, "CREATE") == 0) {
        *status = ops_create(engine, &parsed, out);
    } else if (strcmp(parsed.verb, "UPDATE") == 0) {
        *status = ops_update(engine, &parsed, out);
    } else if (strcmp(parsed.verb, "REMOVE") == 0) {
        *status = ops_remove(engine, &parsed, out);
    } else if (strcmp(parsed.verb, "GENERATE") == 0) {
        *status = ops_generate(engine, &parsed, out);
    } else if (strcmp(parsed.verb, "FILTER") == 0) {
        RecipeList matches;
        *status = srch_filter(engine->reg, &parsed, &matches);
        if (*status == ST_OK) {
            met_render_filter(&matches, out);
        }
    } else if (strcmp(parsed.verb, "RANK") == 0) {
        const char *allowed[] = {"limit"};
        *status = lex_reject_unknown(&parsed, allowed, 1);
        if (*status == ST_OK) {
            int64_t limit = 0;
            *status = lex_parse_int(&parsed, "limit", 1, 20, true, 0, &limit);
            if (*status == ST_OK) {
                RecipeList ordered;
                *status = srch_rank(engine->reg, (int)limit, &ordered);
                if (*status == ST_OK) {
                    met_render_rank(&ordered, reg_size(engine->reg), out);
                }
            }
        }
    } else if (strcmp(parsed.verb, "ROLLBACK") == 0) {
        *status = ops_rollback(engine, &parsed, out);
    } else {
        *status = ST_CMD;
    }
    return true;
}

int app_run(FILE *input) {
    Registry registry;
    JournalLog log;
    OpsEngine engine;
    reg_init(&registry);
    jrn_init(&log);
    ops_init(&engine, &registry, &log);
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), input) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        Output out;
        out_init(&out);
        StatusCode status = ST_OK;
        if (!app_dispatch(line, &engine, &out, &status)) {
            break;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}

int main(void) {
    return app_run(stdin);
}
