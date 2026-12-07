#include "common.h"

static void route(Engine *engine, const char *command, const ArgList *args, Outcome *out) {
    if (strcmp(command, "ADD") == 0) {
        ops_add(engine, args, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(engine, args, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(engine, args, out);
    } else if (strcmp(command, "INSPECT") == 0) {
        ops_inspect(engine, args, out);
    } else if (strcmp(command, "FILTER") == 0) {
        Event ordered[MAX_EVENTS];
        int total = reg_ordered(&engine->registry, ordered);
        srch_filter(ordered, total, args, out);
    } else if (strcmp(command, "REPORT") == 0) {
        if (args->count != 0) {
            out_error(out, ST_BAD_ARG);
        } else {
            Event ordered[MAX_EVENTS];
            int total = reg_ordered(&engine->registry, ordered);
            met_report(ordered, total, out);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, args, out);
    } else {
        out_error(out, ST_SYNTAX);
    }
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char raw[LINE_BUF];
    while (fgets(raw, sizeof raw, stdin) != NULL) {
        ParsedLine parsed = lex_decode(raw);
        if (parsed.is_empty) {
            continue;
        }
        if (!parsed.valid) {
            puts("ERR SYNTAX");
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.args.count == 0) {
                break;
            }
            puts("ERR SYNTAX");
            continue;
        }
        Outcome result;
        route(&engine, parsed.command, &parsed.args, &result);
        for (int i = 0; i < result.count; ++i) {
            puts(result.lines[i]);
        }
    }
    return 0;
}
