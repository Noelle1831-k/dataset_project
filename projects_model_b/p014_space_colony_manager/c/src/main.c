#include "common.h"

static bool exit_args_valid(const LexResult *parsed, Error *err) {
    for (int index = 0; index < parsed->argc; index++) {
        char detail[32];
        snprintf(detail, sizeof(detail), "key=%s", parsed->keys[index]);
        err_set(err, "ARG", detail);
        return false;
    }
    return true;
}

int main(void) {
    static OperationEngine engine;
    ops_init_engine(&engine);
    char input[512];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\r\n")] = '\0';
        LexResult parsed;
        if (!lex_parse_line(input, &parsed)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.blank) {
            continue;
        }
        LineBuffer out;
        lines_reset(&out);
        Error err;
        err_clear(&err);
        bool stop = false;
        bool success = true;
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            success = exit_args_valid(&parsed, &err);
            stop = success;
        } else if (strcmp(parsed.command, "INIT") == 0) {
            success = ops_init_colony(&engine, &parsed, &out, &err);
        } else if (strcmp(parsed.command, "BUILD") == 0) {
            success = ops_build(&engine, &parsed, &out, &err);
        } else if (strcmp(parsed.command, "UPGRADE") == 0) {
            success = ops_upgrade(&engine, &parsed, &out, &err);
        } else if (strcmp(parsed.command, "STEP") == 0) {
            success = ops_step(&engine, &parsed, &out, &err);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            success = ops_rollback(&engine, &parsed, &out, &err);
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            if (!engine.ready) {
                err_set(&err, "STATE", "init_required");
                success = false;
            } else {
                success = srch_filter(&engine.registry, engine.state.planet,
                                       &parsed, &out, &err);
            }
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            if (parsed.argc > 0) {
                char detail[32];
                snprintf(detail, sizeof(detail), "key=%s", parsed.keys[0]);
                err_set(&err, "ARG", detail);
                success = false;
            } else if (!engine.ready) {
                err_set(&err, "STATE", "init_required");
                success = false;
            } else {
                met_render(&engine, &out);
            }
        } else {
            char detail[64];
            snprintf(detail, sizeof(detail), "cmd=%s", parsed.command);
            lex_lower(detail);
            err_set(&err, "COMMAND", detail);
            success = false;
        }
        if (!success) {
            printf("%s\n", err.text);
        } else {
            for (int index = 0; index < out.count; index++) {
                printf("%s\n", out.lines[index]);
            }
        }
        if (stop) {
            return 0;
        }
    }
    return 0;
}
