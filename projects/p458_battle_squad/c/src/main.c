#include "app.h"

static void handle_rank(const char tokens[][MAX_TOKEN_LEN], int count, State *state) {
    if (count < 2 || count > 4) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parser_parse_int(tokens[1], 0, 32, &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    int use_role = 0;
    int role = ROLE_TANK;
    int min_power = 0;
    if (count >= 3 && !parser_is_all(tokens[2])) {
        if (!parser_parse_role(tokens[2], &role)) {
            printf("ERR ROLE\n");
            return;
        }
        use_role = 1;
    }
    if (count == 4 && !parser_parse_int(tokens[3], 0, 500, &min_power)) {
        printf("ERR ARGS\n");
        return;
    }
    Unit *rows[ROSTER_CAP];
    int total = ranking_rows(state, limit, role, use_role, min_power, rows, ROSTER_CAP);
    printf("RANK %d\n", total);
    for (int index = 0; index < total; index += 1) {
        printf("%d %d %s %d\n", index + 1, rows[index]->uid,
               parser_role_name(rows[index]->role), ranking_score(rows[index]));
    }
}

int main(void) {
    State state;
    History history;
    mutation_init(&state);
    history_clear(&history);
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
        int count = parser_split(line, tokens);
        if (count == 0) {
            continue;
        }
        char command[MAX_TOKEN_LEN];
        parser_command(tokens[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            if (count != 1) {
                printf("ERR ARGS\n");
            } else {
                mutation_init(&state);
                history_clear(&history);
                printf("OK INIT\n");
            }
            continue;
        }
        if (strcmp(command, "RECRUIT") == 0) {
            if (count != 6) {
                printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            int power = 0;
            int armor = 0;
            int hp = 0;
            int role = ROLE_TANK;
            int numbers = parser_parse_int(tokens[1], 1, 9999, &uid);
            numbers = numbers && parser_parse_int(tokens[3], 1, 500, &power);
            numbers = numbers && parser_parse_int(tokens[4], 0, 300, &armor);
            numbers = numbers && parser_parse_int(tokens[5], 20, 2000, &hp);
            if (!numbers) {
                printf("ERR ARGS\n");
            } else if (!parser_parse_role(tokens[2], &role)) {
                printf("ERR ROLE\n");
            } else {
                Unit created;
                const char *error = mutation_recruit(&state, uid, role, power, armor, hp, &created);
                if (error == NULL) {
                    history_record_recruit(&history, uid);
                    printf("OK RECRUIT %d %d\n", uid, ranking_score(&created));
                } else {
                    printf("ERR %s\n", error);
                }
            }
            continue;
        }
        if (strcmp(command, "DISMISS") == 0) {
            if (count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            if (!parser_parse_int(tokens[1], 1, 9999, &uid)) {
                printf("ERR ARGS\n");
            } else {
                Unit snapshot;
                const char *error = mutation_dismiss(&state, uid, &snapshot);
                if (error == NULL) {
                    history_record_dismiss(&history, &snapshot);
                    printf("OK DISMISS %d\n", uid);
                } else {
                    printf("ERR %s\n", error);
                }
            }
            continue;
        }
        if (strcmp(command, "DEPLOY") == 0) {
            if (count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            int uid = 0;
            if (!parser_parse_int(tokens[1], 1, 9999, &uid)) {
                printf("ERR ARGS\n");
            } else {
                int active = 0;
                const char *error = mutation_deploy(&state, uid, &active);
                if (error == NULL) {
                    history_record_deploy(&history, uid);
                    printf("OK DEPLOY %d %d\n", uid, active);
                } else {
                    printf("ERR %s\n", error);
                }
            }
            continue;
        }
        if (strcmp(command, "UNDO") == 0) {
            if (count != 1) {
                printf("ERR ARGS\n");
            } else {
                int kind = 0;
                int uid = 0;
                if (history_undo(&history, &state, &kind, &uid)) {
                    printf("OK UNDO %s %d\n", history_kind_name(kind), uid);
                } else {
                    printf("ERR NO_HISTORY\n");
                }
            }
            continue;
        }
        if (strcmp(command, "BATTLE") == 0) {
            if (count != 4) {
                printf("ERR ARGS\n");
                continue;
            }
            int power = 0;
            int armor = 0;
            int hp = 0;
            int numbers = parser_parse_int(tokens[1], -1000000, 1000000, &power);
            numbers = numbers && parser_parse_int(tokens[2], -1000000, 1000000, &armor);
            numbers = numbers && parser_parse_int(tokens[3], -1000000, 1000000, &hp);
            if (!numbers) {
                printf("ERR ARGS\n");
            } else if (power < 1 || power > 9999 || armor < 0 || armor > 9999 || hp < 1 || hp > 99999) {
                printf("ERR BATTLE_RANGE\n");
            } else {
                BattleResult result = analytics_battle(&state, power, armor, hp);
                if (!result.valid) {
                    printf("ERR NO_SQUAD\n");
                } else if (result.win) {
                    printf("BATTLE WIN %d %d\n", result.rounds, result.remaining);
                } else {
                    printf("BATTLE LOSE %d %d\n", result.rounds, result.remaining);
                }
            }
            continue;
        }
        if (strcmp(command, "RANK") == 0) {
            handle_rank(tokens, count, &state);
            continue;
        }
        if (strcmp(command, "STATS") == 0) {
            if (count != 1) {
                printf("ERR ARGS\n");
            } else {
                char output[160];
                analytics_stats(&state, output, (int)sizeof(output));
                printf("%s\n", output);
            }
            continue;
        }
        printf("ERR UNKNOWN\n");
    }
    return 0;
}
