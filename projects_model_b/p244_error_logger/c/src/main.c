#include "common.h"

static void c_main_error(StatusCode status) {
    printf("ERR %s\n", st_code(status));
}

static void c_main_ops(StatusCode status, const OpsResult *result) {
    if (status == ST_OK) {
        printf("%s\n", result->line);
    } else {
        c_main_error(status);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status = lex_tokenize(line, &parsed);
        if (status != ST_OK) {
            c_main_error(status);
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            status = lex_validate(&parsed, NULL, 0, NULL, 0);
            if (status != ST_OK) {
                c_main_error(status);
                continue;
            }
            break;
        }
        if (strcmp(parsed.command, "REGISTER") == 0) {
            OpsResult result;
            status = ops_register(&registry, &journal, &parsed, &result);
            c_main_ops(status, &result);
            continue;
        }
        if (strcmp(parsed.command, "UPDATE") == 0) {
            OpsResult result;
            status = ops_update(&registry, &journal, &parsed, &result);
            c_main_ops(status, &result);
            continue;
        }
        if (strcmp(parsed.command, "RESOLVE") == 0) {
            OpsResult result;
            status = ops_resolve(&registry, &journal, &parsed, &result);
            c_main_ops(status, &result);
            continue;
        }
        if (strcmp(parsed.command, "ROLLBACK") == 0) {
            OpsResult result;
            status = ops_rollback(&registry, &journal, &parsed, &result);
            c_main_ops(status, &result);
            continue;
        }
        if (strcmp(parsed.command, "FILTER") == 0) {
            status = srch_filter(&registry, &parsed);
            if (status != ST_OK) c_main_error(status);
            continue;
        }
        if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&registry, &parsed);
            if (status != ST_OK) c_main_error(status);
            continue;
        }
        if (strcmp(parsed.command, "REPORT") == 0) {
            status = lex_validate(&parsed, NULL, 0, NULL, 0);
            if (status == ST_OK) status = met_report(&registry);
            if (status != ST_OK) c_main_error(status);
            continue;
        }
        if (strcmp(parsed.command, "INSPECT") == 0) {
            status = met_inspect(&registry, &parsed);
            if (status != ST_OK) c_main_error(status);
            continue;
        }
        c_main_error(ST_UNKNOWN);
    }
    jrn_dispose(&journal);
    return 0;
}
