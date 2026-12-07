#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char raw[1024];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);

    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        if (strchr(raw, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                /* Drain an overlong physical line before reporting the error. */
            }
        }
        ParsedLine line;
        StatusCode status = lex_parse_line(raw, &line);
        if (status != ST_OK) {
            printf("%s\n", st_code(status));
            continue;
        }
        if (line.command[0] == '\0') {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (line.args.count != 0) {
                printf("%s\n", st_code(ST_SYNTAX));
                continue;
            }
            return 0;
        }
        char out[MAX_OUTPUT];
        if (strcmp(line.command, "REGISTER") == 0) {
            status = ops_register(&engine, &line.args, out, sizeof(out));
        } else if (strcmp(line.command, "UPDATE") == 0) {
            status = ops_update(&engine, &line.args, out, sizeof(out));
        } else if (strcmp(line.command, "REMOVE") == 0) {
            status = ops_remove(&engine, &line.args, out, sizeof(out));
        } else if (strcmp(line.command, "INSPECT") == 0) {
            status = ops_inspect(&engine, &line.args, out, sizeof(out));
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &line.args, out, sizeof(out));
        } else if (strcmp(line.command, "FILTER") == 0) {
            status = srch_filter(&registry, &line.args);
        } else if (strcmp(line.command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&registry, &line.args);
        } else {
            status = ST_SYNTAX;
        }
        if (status != ST_OK) {
            printf("%s\n", st_code(status));
        } else if (strcmp(line.command, "FILTER") != 0
                   && strcmp(line.command, "LEADERBOARD") != 0) {
            printf("%s\n", out);
        }
    }
    return 0;
}
