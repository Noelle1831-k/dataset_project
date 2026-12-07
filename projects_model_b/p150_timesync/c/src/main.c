#include "common.h"

static const char *status_text(StatusCode code) {
    switch (code) {
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_RANGE: return "ERR RANGE";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_COMMAND: return "ERR COMMAND";
        case ST_INTERNAL: return "ERR INTERNAL";
        default: return "";
    }
}

static void print_result(StatusCode code, const char *line) {
    if (code == ST_OK) {
        printf("%s\n", line);
    } else {
        printf("%s\n", status_text(code));
    }
}

static bool handle_line(const TokenList *tokens, Registry *reg, Journal *journal) {
    char command[TOKEN_LEN];
    lex_upper_copy(tokens->items[0], command, sizeof(command));
    char line[256];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        printf("BYE\n");
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        print_result(ops_register(reg, journal, tokens, line, sizeof(line)), line);
    } else if (strcmp(command, "UPDATE") == 0) {
        print_result(ops_update(reg, journal, tokens, line, sizeof(line)), line);
    } else if (strcmp(command, "REMOVE") == 0) {
        print_result(ops_remove(reg, journal, tokens, line, sizeof(line)), line);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        print_result(ops_rollback(reg, journal, tokens, line, sizeof(line)), line);
    } else if (strcmp(command, "FILTER") == 0) {
        SearchSpec spec;
        if (!srch_parse_filters(tokens, &spec)) {
            printf("ERR ARG\n");
        } else {
            Task rows[TASK_CAP];
            size_t count = srch_filtered(reg, &spec, rows, TASK_CAP);
            printf("FILTER total=%zu\n", count);
            for (size_t index = 0; index < count; ++index) {
                met_format_row(&rows[index], line, sizeof(line));
                printf("%s\n", line);
            }
        }
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t limit = 0;
        if (tokens->count != 2) {
            printf("ERR SYNTAX\n");
        } else if (!lex_parse_int64(tokens->items[1], &limit) ||
                   limit < 0 || limit > 100) {
            printf("ERR ARG\n");
        } else {
            Task rows[TASK_CAP];
            size_t count = srch_leaderboard(reg, (int)limit, rows, TASK_CAP);
            printf("LEADERBOARD n=%zu\n", count);
            for (size_t index = 0; index < count; ++index) {
                met_format_rank((int)index + 1, &rows[index], line, sizeof(line));
                printf("%s\n", line);
            }
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            MetricSummary summary;
            met_compute(reg, &summary);
            met_format_report(&summary, line, sizeof(line));
            printf("%s\n", line);
        }
    } else {
        printf("ERR COMMAND\n");
    }
    return false;
}

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    jrn_init(&journal);
    char input[1024];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        TokenList tokens;
        lex_tokenize(input, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (handle_line(&tokens, &reg, &journal)) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
