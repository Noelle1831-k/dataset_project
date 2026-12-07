#include "common.h"

int main(void) {
    char line[INPUT_LINE_MAX];
    char *tokens[MAX_TOKENS];
    Registry registry;
    Journal journal;
    Engine engine;
    static Output out;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        const char *command;
        int argc;
        int i;
        if (count == 0) {
            continue;
        }
        command = tokens[0];
        argc = count - 1;
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (argc != 0) {
                out_reset(&out);
                out_error(&out, ST_BAD_ARG);
                for (i = 0; i < out.count; ++i) {
                    puts(out.lines[i]);
                }
                continue;
            }
            break;
        }
        out_reset(&out);
        if (strcmp(command, "ADD_ROAD") == 0) {
            ops_add(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "UPDATE_ROAD") == 0) {
            ops_update(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "REMOVE_ROAD") == 0) {
            ops_remove(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "INSPECT") == 0) {
            ops_inspect(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "ROUTE") == 0) {
            ops_route(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "FILTER") == 0) {
            ops_filter(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            ops_leaderboard(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&engine, tokens + 1, argc, &out);
        } else if (strcmp(command, "REPORT") == 0) {
            ops_report(&engine, tokens + 1, argc, &out);
        } else {
            out_error(&out, ST_UNKNOWN_CMD);
        }
        for (i = 0; i < out.count; ++i) {
            puts(out.lines[i]);
        }
    }
    return 0;
}
