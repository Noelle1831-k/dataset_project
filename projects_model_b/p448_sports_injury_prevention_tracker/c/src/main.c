#include "common.h"

static bool is_mutating(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "LOG") == 0 ||
           strcmp(command, "UPDATE") == 0;
}

static bool dispatch(Registry *registry, const ParsedLine *parsed) {
    if (strcmp(parsed->command, "REGISTER") == 0) {
        char sport[12];
        const char *error = lex_sport(parsed, sport);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return false;
        }
        return ops_register(registry, parsed, sport);
    }
    if (strcmp(parsed->command, "LOG") == 0) {
        return ops_log(registry, parsed);
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        return ops_update(registry, parsed);
    }
    if (strcmp(parsed->command, "PLAN") == 0) {
        return ops_plan(registry, parsed);
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        return srch_filter(registry, parsed);
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, parsed);
    }
    printf("ERR UNKNOWN_CMD\n");
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal, &registry);
    char line[2048];
    bool running = true;
    while (running && fgets(line, sizeof line, stdin) != NULL) {
        ParsedLine parsed;
        lex_parse(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (parsed.error != NULL) {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.argc != 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            running = false;
            continue;
        }
        if (strcmp(parsed.command, "ROLLBACK") == 0) {
            int64_t steps = 0;
            const char *error = lex_int(&parsed, "steps", 1, 100, true, &steps);
            if (error != NULL) {
                printf("ERR %s\n", error);
                continue;
            }
            if (parsed.argc != 1) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            int64_t reverted = 0;
            StatusCode status = jrn_rollback(&journal, steps, &reverted);
            if (status == ST_EMPTY) {
                printf("ERR NO_HISTORY\n");
            } else {
                printf("OK ROLLBACK reverted=%" PRId64 " remaining=%zu\n",
                       reverted, jrn_depth(&journal));
            }
            continue;
        }
        bool mutating = is_mutating(parsed.command);
        Snapshot before;
        before.athletes = NULL;
        before.episodes = NULL;
        before.athlete_count = 0;
        before.episode_count = 0;
        before.next_episode = 1;
        if (mutating) {
            reg_snapshot(&registry, &before);
        }
        bool ok = dispatch(&registry, &parsed);
        if (mutating) {
            if (ok) {
                jrn_record(&journal, before, parsed.command);
            } else {
                snap_free(&before);
            }
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
