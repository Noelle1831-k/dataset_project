#include "common.h"

static StatusCode dispatch(const ParsedLine *line, Registry *registry, Journal *journal,
                           bool *stop) {
    const char *command = line->command;
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (line->nparams > 0) {
            return ST_BAD_ARG;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, line);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(registry, journal, line);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, line);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, line);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(registry, line);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, line);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(registry, line);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[4096];
    bool stop = false;
    reg_init(&registry);
    jrn_init(&journal);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            printf("%s\n", lex_error(status));
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        status = dispatch(&parsed, &registry, &journal, &stop);
        if (status != ST_OK) {
            printf("%s\n", lex_error(status));
        }
    }
    return 0;
}
