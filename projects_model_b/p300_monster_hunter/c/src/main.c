#include "common.h"

static StatusCode route_command(const char *command, const Args *args,
                                Registry *reg, Journal *journal,
                                char *out, size_t cap, bool *stop) {
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (args->count != 0) {
            return ST_BAD_ARG;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, args, out, cap);
    }
    if (strcmp(command, "HUNT") == 0) {
        return ops_hunt(reg, journal, args, out, cap);
    }
    if (strcmp(command, "CRAFT") == 0) {
        return ops_craft(reg, journal, args, out, cap);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, args, out, cap);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(reg, args, out, cap);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(reg, args, out, cap);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(reg, journal, args, out, cap);
    }
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[MAX_LINE];
    char command[MAX_VALUE];
    char output[MAX_OUTPUT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Args args;
        StatusCode status = lex_parse_line(line, command, sizeof(command), &args);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        bool stop = false;
        status = route_command(command, &args, &registry, &journal, output,
                               sizeof(output), &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        if (stop) {
            return 0;
        }
        printf("%s\n", output);
    }
    return 0;
}
