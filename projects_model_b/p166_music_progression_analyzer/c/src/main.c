#include "common.h"

static StatusCode route(Registry *reg, Journal *journal, const ParsedLine *parsed, int *stop) {
    if (strcmp(parsed->command, "EXIT") == 0 || strcmp(parsed->command, "QUIT") == 0) {
        if (parsed->argc != 0) {
            return ST_BAD_ARG;
        }
        *stop = 1;
        return ST_OK;
    }
    if (strcmp(parsed->command, "DEFINE") == 0) {
        return ops_define(reg, journal, parsed);
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        return ops_update(reg, journal, parsed);
    }
    if (strcmp(parsed->command, "REMOVE") == 0) {
        return ops_remove(reg, journal, parsed);
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        return srch_filter(reg, parsed);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        return met_report(reg, parsed);
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, parsed);
    }
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Registry registry;
    Journal *journal;
    char line[LINE_CAP];
    reg_init(&registry);
    journal = jrn_create();
    if (journal == NULL) {
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        int stop = 0;
        status = route(&registry, journal, &parsed, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
        }
        if (stop) {
            break;
        }
    }
    jrn_destroy(journal);
    return 0;
}
