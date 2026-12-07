#include "common.h"

int main(void) {
    Engine engine;
    char line[2048];
    char command[32];
    char error[32];
    char output[512];
    KeyValue args[MAX_ARGS];
    int arg_count = 0;
    int status = ops_engine_init(&engine, error);
    if (status != ST_OK) {
        printf("%s\n", error);
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        RankRow rows[MAX_PARTIES];
        int row_count = 0;
        int64_t limit = 0;
        if (lex_is_blank(line) == ST_OK) {
            continue;
        }
        error[0] = '\0';
        status = lex_parse_line(line, command, sizeof(command), args, &arg_count,
                                error);
        if (status != ST_OK) {
            printf("%s\n", error);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "RANK") == 0) {
            const char *allowed[] = {"top"};
            const char *required[] = {"top"};
            status = ops_check_keys(args, arg_count, allowed, required, 1, 1,
                                    error);
            if (status == ST_OK) {
                status = lex_decode_int(args[0].value, 1, 1000, &limit, error);
            }
            if (status == ST_OK) {
                srch_rank(&engine.parties, &engine.registry, (int)limit, rows,
                          &row_count);
                met_print_rank(rows, row_count);
            } else {
                printf("%s\n", error);
            }
            continue;
        }
        status = ops_execute(&engine, command, args, arg_count, output,
                             sizeof(output), error);
        if (status == ST_OK) {
            printf("%s\n", output);
        } else {
            printf("%s\n", error);
        }
    }
    ops_engine_free(&engine);
    return 0;
}
