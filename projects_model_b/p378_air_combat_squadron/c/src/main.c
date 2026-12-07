#include "common.h"

static Engine g_engine;

static StatusCode route(char **tokens, int count) {
    char command[NAME_LEN];
    if (!lex_name(tokens[0], command, 1)) return ST_UNKNOWN;
    char **args = tokens + 1;
    int nargs = count - 1;
    if (strcmp(command, "DEPLOY") == 0) {
        return ops_deploy(&g_engine.repo, &g_engine.journal, args, nargs);
    }
    if (strcmp(command, "ENGAGE") == 0) {
        return ops_engage(&g_engine.repo, &g_engine.journal, args, nargs);
    }
    if (strcmp(command, "SUPPLY") == 0) {
        return ops_supply(&g_engine.repo, &g_engine.journal, args, nargs);
    }
    if (strcmp(command, "FILTER") == 0) {
        int has_role = 0, has_status = 0, has_score = 0;
        char role[NAME_LEN], status[NAME_LEN];
        int64_t min_score = 0;
        for (int index = 0; index < nargs; index++) {
            char key[NAME_LEN], val[NAME_LEN];
            if (!lex_filter_pair(args[index], key, val)) return ST_BAD_ARG;
            if (strcmp(key, "role") == 0 && !has_role) {
                if (!lex_role(val, role)) return ST_BAD_ARG;
                has_role = 1;
            } else if (strcmp(key, "status") == 0 && !has_status) {
                if (!lex_status(val, status)) return ST_BAD_ARG;
                has_status = 1;
            } else if (strcmp(key, "min_score") == 0 && !has_score) {
                if (!lex_parse_i64(val, 0, 1000000000LL, &min_score)) return ST_BAD_ARG;
                has_score = 1;
            } else {
                return ST_BAD_ARG;
            }
        }
        if (!has_role && !has_status && !has_score) return ST_BAD_ARG;
        srch_filter(&g_engine.repo, has_role ? role : NULL,
            has_status ? status : NULL, has_score, min_score);
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t limit = 0;
        if (nargs != 1) return ST_SYNTAX;
        if (!lex_parse_i64(args[0], 1, 10, &limit)) return ST_BAD_ARG;
        srch_leaderboard(&g_engine.repo, limit);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        if (nargs != 1) return ST_SYNTAX;
        if (!lex_parse_i64(args[0], 1, 32, &steps)) return ST_BAD_ARG;
        StatusCode status = jrn_rollback(&g_engine.journal, &g_engine.repo, steps);
        if (status != ST_OK) return status;
        printf("OK ROLLBACK steps=%" PRId64 " units=%d ops=%" PRId64 "\n",
            steps, g_engine.repo.count, g_engine.repo.operations);
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (nargs != 0) return ST_SYNTAX;
        met_report(&g_engine.repo);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void) {
    char line[512];
    reg_init(&g_engine.repo);
    jrn_init(&g_engine.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = lex_split(line, tokens, TOKEN_MAX);
        if (count == 0) continue;
        char command[NAME_LEN];
        if (!lex_name(tokens[0], command, 1)) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        StatusCode status = route(tokens, count);
        if (status != ST_OK) printf("ERR %s\n", met_status_code(status));
    }
    return 0;
}
