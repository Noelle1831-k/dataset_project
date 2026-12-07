#include "common.h"

static bool known_command(const char *command) {
    const char *commands[] = {"REGISTER", "UPDATE", "REMOVE", "RATE", "ROLLBACK",
                              "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT"};
    for (int i = 0; i < 10; i++) {
        if (strcmp(command, commands[i]) == 0) return true;
    }
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    journal.count = 0;
    char line[LINE_LEN];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_PARTS][TOKEN_LEN];
        int token_count = 0;
        if (lex_split_line(line, tokens, &token_count) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (token_count == 0) continue;
        char command[TOKEN_LEN];
        strcpy(command, tokens[0]);
        lex_upper(command);
        if (!known_command(command)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Pair pairs[MAX_PAIRS];
        int pair_count = 0;
        if (lex_decode_pairs(tokens, token_count, pairs, &pair_count) != ST_OK
            || !ops_accepted_keys(command, pairs, pair_count)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        char out[OUT_LEN];
        if (strcmp(command, "EXIT") == 0) {
            printf("BYE\n");
            stop = true;
        } else if (strcmp(command, "REGISTER") == 0) {
            ops_register(&registry, &journal, pairs, pair_count, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "UPDATE") == 0) {
            ops_update(&registry, &journal, pairs, pair_count, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "REMOVE") == 0) {
            ops_remove(&registry, &journal, pairs, pair_count, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "RATE") == 0) {
            ops_rate(&registry, &journal, pairs, pair_count, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&registry, &journal, pairs, pair_count, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "FILTER") == 0) {
            Criteria criteria;
            if (srch_parse_filter(pairs, pair_count, &criteria) != ST_OK) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            Story matches[MAX_STORIES];
            int matched = srch_filter(&registry, &criteria, matches);
            printf("FILTER count=%d\n", matched);
            for (int i = 0; i < matched; i++) {
                met_format_story(&matches[i], "STORY", out, sizeof(out));
                printf("%s\n", out);
            }
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            int64_t limit = 5;
            if (lex_get(pairs, pair_count, "limit") != NULL
                && (!lex_parse_i64(lex_get(pairs, pair_count, "limit"), &limit)
                    || limit < 1 || limit > 100)) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            Story rows[MAX_STORIES];
            int ranked = srch_leaderboard(&registry, limit, rows);
            printf("LEADERBOARD count=%d\n", ranked);
            for (int i = 0; i < ranked; i++) {
                met_format_rank((int64_t)i + 1, &rows[i], out, sizeof(out));
                printf("%s\n", out);
            }
        } else if (strcmp(command, "REPORT") == 0) {
            met_report(&registry, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "INSPECT") == 0) {
            const char *id = lex_get(pairs, pair_count, "id");
            if (id == NULL || id[0] == '\0') {
                printf("ERR BAD_ARG\n");
                continue;
            }
            Story *story = reg_find(&registry, id);
            if (story == NULL) {
                printf("ERR NOT_FOUND\n");
            } else {
                met_format_story(story, "INSPECT", out, sizeof(out));
                printf("%s\n", out);
            }
        }
    }
    if (!stop) printf("BYE\n");
    return 0;
}
