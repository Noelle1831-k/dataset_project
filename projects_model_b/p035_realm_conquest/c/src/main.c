#include "common.h"

int main(void) {
    Registry reg;
    Journal journal;
    reg_clear(&reg);
    jrn_init(&journal);
    char line[4096];
    char parts[MAX_TOKENS][TOKEN_CAP];
    Pair args[MAX_PAIRS];
    char response[8192];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int token_count = lex_tokenize(line, parts, MAX_TOKENS);
        if (token_count == 0) {
            continue;
        }
        if (token_count < 0) {
            fputs("ERR BAD_ARGS\n", stdout);
            continue;
        }
        int nargs = lex_parse_pairs(parts + 1, token_count - 1, args, MAX_PAIRS);
        if (nargs < 0) {
            fputs("ERR BAD_ARGS\n", stdout);
            continue;
        }
        const char *command = parts[0];
        bool stop = false;
        if (strcmp(command, "INIT") == 0) {
            ops_init_realm(&reg, &journal, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "RECRUIT") == 0) {
            ops_recruit(&reg, &journal, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "MARCH") == 0) {
            ops_march(&reg, &journal, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&reg, &journal, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "FILTER") == 0) {
            srch_select(&reg, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "REPORT") == 0) {
            met_report(&reg, args, nargs, response, sizeof(response));
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (nargs != 0) {
                snprintf(response, sizeof(response), "ERR BAD_ARGS");
            } else {
                snprintf(response, sizeof(response), "OK EXIT");
                stop = true;
            }
        } else {
            snprintf(response, sizeof(response), "ERR UNKNOWN_CMD");
        }
        fputs(response, stdout);
        fputc('\n', stdout);
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
