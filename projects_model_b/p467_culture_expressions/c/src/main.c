#include "common.h"

static void dispatch(const char *command, Registry *reg, Journal *journal, const Args *args) {
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(reg, journal, args);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(reg, journal, args);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(reg, journal, args);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, args);
    } else if (strcmp(command, "FILTER") == 0) {
        srch_filter(reg, args);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        srch_leaderboard(reg, args);
    } else if (strcmp(command, "REPORT") == 0) {
        met_report(reg, args);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Registry reg;
    Journal journal;
    char line[4096];
    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[16];
        Args args;
        StatusCode status;
        if (strspn(line, " \t\r\n") == strlen(line)) continue;
        status = lex_parse(line, command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_code(status));
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (args.count != 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        dispatch(command, &reg, &journal, &args);
    }
    return 0;
}
