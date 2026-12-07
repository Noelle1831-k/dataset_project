#include "common.h"

static StatusCode main_dispatch(const char *command, Registry *registry,
                                Journal *journal, const LexRequest *request) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, request);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(registry, journal, request);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, request);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, request);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(registry, request);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, request);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(registry, request);
    }
    return ST_UNKNOWN;
}

int main(void) {
    char line[NOTE_LINE + 4];
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexRequest request;
        StatusCode code;
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }
        code = lex_parse(line, &request);
        if (code != ST_OK) {
            printf("ERR %s\n", lex_status_name(code));
            continue;
        }
        if (strcmp(request.command, "EXIT") == 0
            || strcmp(request.command, "QUIT") == 0) {
            break;
        }
        code = main_dispatch(request.command, &registry, &journal, &request);
        if (code != ST_OK) {
            printf("ERR %s\n", lex_status_name(code));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
