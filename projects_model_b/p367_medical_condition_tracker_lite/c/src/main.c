#include "common.h"

static bool handle(Engine *engine, const ParsedLine *line) {
    const char *command = line->command;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0 ||
        strcmp(command, "EOF") == 0) {
        if (lex_expect_args(line, 0)) {
            return false;
        }
        printf("ERR SYNTAX\n");
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        if (!lex_expect_args(line, 4)) {
            printf("ERR SYNTAX\n");
        } else if (!lex_valid_identifier(line->tokens[1], MAX_ID_LEN) ||
                   !lex_valid_identifier(line->tokens[2], MAX_NAME_LEN)) {
            printf("ERR ARG\n");
        } else {
            int64_t severity = 0;
            int64_t duration = 0;
            if (!lex_bounded_int(line->tokens[3], 1, 10, &severity) ||
                !lex_bounded_int(line->tokens[4], 0, 3650, &duration)) {
                printf("ERR RANGE\n");
            } else {
                ops_register(engine, line->tokens[1], line->tokens[2], severity, duration);
            }
        }
    } else if (strcmp(command, "UPDATE") == 0) {
        if (!lex_expect_args(line, 3)) {
            printf("ERR SYNTAX\n");
        } else if (!lex_valid_identifier(line->tokens[1], MAX_ID_LEN)) {
            printf("ERR ARG\n");
        } else {
            int64_t severity = 0;
            int64_t duration = 0;
            if (!lex_bounded_int(line->tokens[2], 1, 10, &severity) ||
                !lex_bounded_int(line->tokens[3], 0, 3650, &duration)) {
                printf("ERR RANGE\n");
            } else {
                ops_update(engine, line->tokens[1], severity, duration);
            }
        }
    } else if (strcmp(command, "LOG") == 0) {
        if (!lex_expect_args(line, 4)) {
            printf("ERR SYNTAX\n");
        } else if (!lex_valid_identifier(line->tokens[1], MAX_ID_LEN) ||
                   !lex_valid_identifier(line->tokens[2], MAX_ID_LEN)) {
            printf("ERR ARG\n");
        } else {
            int64_t severity = 0;
            int64_t minutes = 0;
            if (!lex_bounded_int(line->tokens[3], 1, 10, &severity) ||
                !lex_bounded_int(line->tokens[4], 0, 1440, &minutes)) {
                printf("ERR RANGE\n");
            } else {
                ops_log(engine, line->tokens[1], line->tokens[2], severity, minutes);
            }
        }
    } else if (strcmp(command, "REMOVE") == 0) {
        if (!lex_expect_args(line, 1)) {
            printf("ERR SYNTAX\n");
        } else if (!lex_valid_identifier(line->tokens[1], MAX_ID_LEN)) {
            printf("ERR ARG\n");
        } else {
            ops_remove(engine, line->tokens[1]);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        if (!lex_expect_args(line, 1)) {
            printf("ERR SYNTAX\n");
        } else {
            int64_t steps = 0;
            if (!lex_bounded_int(line->tokens[1], 1, MAX_JOURNAL, &steps)) {
                printf("ERR ARG\n");
            } else {
                ops_rollback(engine, (int)steps);
            }
        }
    } else if (strcmp(command, "FILTER") == 0) {
        if (!lex_expect_args(line, 2)) {
            printf("ERR SYNTAX\n");
        } else {
            int64_t min_severity = 0;
            int64_t min_duration = 0;
            if (!lex_bounded_int(line->tokens[1], 0, 10, &min_severity) ||
                !lex_bounded_int(line->tokens[2], 0, 3650, &min_duration)) {
                printf("ERR ARG\n");
            } else {
                srch_print_filter(&engine->registry, min_severity, min_duration);
            }
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (!lex_expect_args(line, 1)) {
            printf("ERR SYNTAX\n");
        } else if (lex_equals_ci(line->tokens[1], "ALL")) {
            met_print_report_all(&engine->registry);
        } else if (!lex_valid_identifier(line->tokens[1], MAX_ID_LEN)) {
            printf("ERR ARG\n");
        } else {
            const Condition *record = reg_find_const(&engine->registry, line->tokens[1]);
            if (record == NULL) {
                printf("ERR NOT_FOUND\n");
            } else {
                met_print_report(record);
            }
        }
    } else {
        printf("ERR UNKNOWN_COMMAND\n");
    }
    return true;
}

int main(void) {
    Engine *engine = (Engine *)malloc(sizeof(Engine));
    if (engine == NULL) {
        return 0;
    }
    ops_init(engine);
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        raw[strcspn(raw, "\r\n")] = '\0';
        ParsedLine line;
        lex_tokenize(raw, &line);
        if (line.count == 0) {
            continue;
        }
        if (!handle(engine, &line)) {
            break;
        }
    }
    free(engine);
    return 0;
}
