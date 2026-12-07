#include "common.h"

static StatusCode dispatch(Registry *registry, Journal *journal, int64_t *turns,
                           const Command *command, Result *result) {
    if (strcmp(command->verb, "REGISTER") == 0) {
        return ops_register(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "BUILD") == 0) {
        return ops_build(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "ACT") == 0) {
        return ops_act(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "STEP") == 0) {
        return ops_step(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "DIPLOMACY") == 0) {
        return ops_diplomacy(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, turns, command, result);
    }
    if (strcmp(command->verb, "QUERY") == 0) {
        const char *mode = lex_get(command, "mode");
        if (mode == NULL) {
            result_fail(result, ST_BAD_ARG);
            return ST_BAD_ARG;
        }
        if (strcmp(mode, "state") == 0) {
            const char *const required[] = {"mode"};
            StatusCode status = lex_check_keys(command, required, 1, NULL, 0);
            if (status != ST_OK) {
                result_fail(result, status);
                return status;
            }
            return met_state(registry, *turns, result);
        }
        if (strcmp(mode, "report") == 0) return srch_report(registry, command, result);
        if (strcmp(mode, "filter") == 0) return srch_filter(registry, command, result);
        if (strcmp(mode, "leaderboard") == 0) return srch_leaderboard(registry, command, result);
        if (strcmp(mode, "metrics") == 0) {
            const char *const required[] = {"mode"};
            StatusCode status = lex_check_keys(command, required, 1, NULL, 0);
            if (status != ST_OK) {
                result_fail(result, status);
                return status;
            }
            return met_rollup(registry, result);
        }
        result_fail(result, ST_BAD_ARG);
        return ST_BAD_ARG;
    }
    result_fail(result, ST_SYNTAX);
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    jrn_init(&journal, JRN_LIMIT);
    int64_t turns = 0;
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        Command command;
        StatusCode status = lex_tokenize(input, &command);
        if (status == ST_EMPTY) continue;
        if (status != ST_OK) {
            printf("ERR %s\n", st_error(status));
            continue;
        }
        if (strcmp(command.verb, "EXIT") == 0 || strcmp(command.verb, "QUIT") == 0) {
            if (command.pcount > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        Result result;
        result_ok(&result);
        status = dispatch(&registry, &journal, &turns, &command, &result);
        if (status == ST_OK) {
            for (int i = 0; i < result.count; ++i) printf("%s\n", result.lines[i]);
        } else {
            printf("ERR %s\n", st_error(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
