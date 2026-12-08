#include "common.h"

static StatusCode check_arity(const CommandLine *command) {
    static const char *const register_keys[] = {"id", "vehicle", "speed", "accel", "handling"};
    static const char *const tune_keys[] = {"id", "setup"};
    static const char *const race_keys[] = {"track", "weather"};
    static const char *const filter_keys[] = {"vehicle", "min_speed"};
    static const char *const leaderboard_keys[] = {"top"};
    static const char *const report_keys[] = {"id"};
    static const char *const rollback_keys[] = {"steps"};
    if (strcmp(command->verb, "REGISTER") == 0) return lex_require(command, register_keys, 5, NULL, 0) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "TUNE") == 0) return lex_require(command, tune_keys, 2, NULL, 0) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "RACE") == 0) return lex_require(command, race_keys, 2, NULL, 0) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "FILTER") == 0) return lex_require(command, NULL, 0, filter_keys, 2) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "LEADERBOARD") == 0) return lex_require(command, leaderboard_keys, 1, NULL, 0) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "REPORT") == 0) return lex_require(command, report_keys, 1, NULL, 0) ? ST_OK : ST_SYNTAX;
    if (strcmp(command->verb, "ROLLBACK") == 0) return lex_require(command, rollback_keys, 1, NULL, 0) ? ST_OK : ST_SYNTAX;
    return ST_UNKNOWN;
}

static StatusCode run_journaled(Registry *registry, Journal *journal,
                                const char *label, const CommandLine *command) {
    int count = 0;
    Racer *before = reg_snapshot(registry, &count);
    StatusCode status;
    if (strcmp(label, "REGISTER") == 0) {
        status = ops_register(registry, command);
    } else if (strcmp(label, "TUNE") == 0) {
        status = ops_tune(registry, command);
    } else {
        status = ops_race(registry, command);
    }
    if (status == ST_OK) {
        if (!jrn_record(journal, label, before, count)) {
            free(before);
            return ST_BAD_ARG;
        }
    } else {
        free(before);
    }
    return status;
}

static StatusCode dispatch(Registry *registry, Journal *journal, const CommandLine *command) {
    if (strcmp(command->verb, "REGISTER") == 0) {
        return run_journaled(registry, journal, "REGISTER", command);
    }
    if (strcmp(command->verb, "TUNE") == 0) {
        return run_journaled(registry, journal, "TUNE", command);
    }
    if (strcmp(command->verb, "RACE") == 0) {
        return run_journaled(registry, journal, "RACE", command);
    }
    if (strcmp(command->verb, "FILTER") == 0) return srch_filter(registry, command);
    if (strcmp(command->verb, "LEADERBOARD") == 0) {
        int64_t top = 0;
        if (!lex_parse_int(lex_value(command, "top"), 1, 20, &top)) return ST_BAD_ARG;
        return srch_leaderboard(registry, top);
    }
    if (strcmp(command->verb, "REPORT") == 0) {
        char id[16];
        if (!lex_valid_id(lex_value(command, "id"), id, sizeof(id))) return ST_BAD_ARG;
        return met_report(registry, id);
    }
    if (strcmp(command->verb, "ROLLBACK") == 0) {
        int64_t steps = 0;
        if (!lex_parse_int(lex_value(command, "steps"), 1, 64, &steps)) return ST_BAD_ARG;
        if (jrn_size(journal) == 0) return ST_EMPTY;
        int restored = jrn_rollback(journal, registry, (int)steps);
        if (restored < 0) return ST_BAD_ARG;
        printf("OK ROLLBACK %" PRId64 " restored=%d\n", steps, restored);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        CommandLine command;
        StatusCode parsed = lex_parse_line(line, &command);
        if (parsed == ST_EMPTY) continue;
        if (parsed != ST_OK) {
            printf("ERR %s\n", lex_status_name(parsed));
            continue;
        }
        if (strcmp(command.verb, "EXIT") == 0 || strcmp(command.verb, "QUIT") == 0) break;
        StatusCode arity = check_arity(&command);
        if (arity == ST_UNKNOWN) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        if (arity != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        StatusCode status = dispatch(&registry, &journal, &command);
        if (status != ST_OK) printf("ERR %s\n", lex_status_name(status));
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
