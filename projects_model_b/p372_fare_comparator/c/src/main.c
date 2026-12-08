#include "common.h"

static Engine application;

static StatusCode dispatch(const char *command, const Args *args) {
    StatusCode status;
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(&application, args);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(&application, args);
    }
    if (strcmp(command, "QUOTE") == 0) {
        return ops_quote(&application, args);
    }
    if (strcmp(command, "FILTER") == 0) {
        char mode[16];
        int64_t maximum = 0;
        int count;
        status = dom_filter_request(args, mode, sizeof mode, &maximum);
        if (status != ST_OK) {
            return status;
        }
        count = srch_filter(&application.reg, mode, maximum);
        met_filter(srch_rows, count);
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        Row rows[MAX_PROVIDERS];
        int limit = 0;
        int count;
        status = dom_k_request(args, &limit);
        if (status != ST_OK) {
            return status;
        }
        count = srch_leaderboard(&application.reg, limit, rows, MAX_PROVIDERS);
        met_leaderboard(rows, count);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(&application, args);
    }
    if (strcmp(command, "REPORT") == 0) {
        Stats stats;
        if (args->count != 0) {
            return ST_BAD_SYNTAX;
        }
        srch_stats(&application.reg, &stats);
        met_report(&stats, reg_provider_count(&application.reg));
        return ST_OK;
    }
    return ST_UNKNOWN;
}

static void run(void) {
    char line[LINE_CAP];
    char command[ARG_KEY];
    Args args;
    while (fgets(line, sizeof line, stdin) != NULL) {
        char first[ARG_KEY];
        StatusCode status;
        if (sscanf(line, "%31s", first) == 1) {
            size_t i;
            for (i = 0; first[i] != '\0'; ++i) {
                first[i] = (char)toupper((unsigned char)first[i]);
            }
            if (strcmp(first, "EXIT") == 0 || strcmp(first, "QUIT") == 0) {
                break;
            }
        }
        status = lex_parse(line, command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", met_status_text(status));
            continue;
        }
        if (command[0] == '\0') {
            continue;
        }
        status = dispatch(command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", met_status_text(status));
        }
    }
}

int main(void) {
    run();
    return 0;
}
