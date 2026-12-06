#include "app.h"

static App g_app;

static bool is_known(const char *command) {
    const char *known[8] = {"INIT", "BUILD", "TRAIN", "TURN", "MARCH", "UNDO", "RANK", "STATS"};
    for (int index = 0; index < 8; index += 1) {
        if (strcmp(command, known[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool bounded(const char *text, int low, int high, int *value,
                    const char **error) {
    int parsed = 0;
    if (!parse_int(text, &parsed)) {
        *error = "SYNTAX";
        return false;
    }
    if (parsed < low || parsed > high) {
        *error = "ARGS";
        return false;
    }
    *value = parsed;
    return true;
}

static void handle_init(char **tokens, int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        int parsed = 0;
        if (!parse_int(tokens[index + 1], &parsed)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (parsed < 0 || parsed > 1000000) {
            printf("ERR ARGS\n");
            return;
        }
        values[index] = parsed;
    }
    reset_world(&g_app, values[0], values[1], values[2], values[3]);
    clear_history(&g_app);
    printf("OK INIT\n");
}

static void handle_build(char **tokens, int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int building = building_index(tokens[1]);
    if (building < 0) {
        printf("ERR ARGS\n");
        return;
    }
    int amount = 0;
    const char *error = NULL;
    if (!bounded(tokens[2], 1, 100, &amount, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    const char *failure = do_build(&g_app, building, amount);
    if (failure != NULL) {
        printf("ERR %s\n", failure);
        return;
    }
    printf("OK BUILD %s %d %d\n", tokens[1], amount,
           total_buildings(&g_app.kingdoms[0]));
}

static void handle_train(char **tokens, int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int unit = unit_index(tokens[1]);
    if (unit < 0) {
        printf("ERR ARGS\n");
        return;
    }
    int amount = 0;
    const char *error = NULL;
    if (!bounded(tokens[2], 1, 500, &amount, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    const char *failure = do_train(&g_app, unit, amount);
    if (failure != NULL) {
        printf("ERR %s\n", failure);
        return;
    }
    printf("OK TRAIN %s %d %d\n", tokens[1], amount,
           army_total(&g_app.kingdoms[0]));
}

static void handle_turn(char **tokens, int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int ticks = 0;
    const char *error = NULL;
    if (!bounded(tokens[1], 1, 50, &ticks, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    do_turn(&g_app, ticks);
    printf("OK TURN %d %d %d\n", g_app.tick, g_app.kingdoms[0].gold,
           g_app.kingdoms[0].food);
}

static void handle_march(char **tokens, int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    int unit = unit_index(tokens[2]);
    if (unit < 0) {
        printf("ERR ARGS\n");
        return;
    }
    int amount = 0;
    const char *error = NULL;
    if (!bounded(tokens[3], 1, 500, &amount, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    MarchResult outcome;
    memset(&outcome, 0, sizeof(outcome));
    const char *failure = do_march(&g_app, tokens[1], unit, amount, &outcome);
    if (failure != NULL) {
        printf("ERR %s\n", failure);
        return;
    }
    printf("OK MARCH %s %s %d %d %d\n", tokens[1],
           outcome.win ? "WIN" : "LOSE", outcome.lost, outcome.defender_lost,
           outcome.lands);
}

static void handle_undo(char **tokens, int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!undo(&g_app)) {
        printf("ERR HISTORY\n");
        return;
    }
    printf("OK UNDO %d\n", history_depth(&g_app));
}

static void handle_rank(char **tokens, int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    Kingdom *ranked[KINGDOM_COUNT];
    int total = rank_order(&g_app, ranked);
    for (int index = 0; index < total; index += 1) {
        Kingdom *kingdom = ranked[index];
        printf("RANK %d %s %d %d %d %d\n", index + 1, kingdom->kid,
               score(kingdom), army_total(kingdom), kingdom->lands,
               kingdom->gold);
    }
    printf("END\n");
}

static void handle_stats(char **tokens, int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    char first[160];
    char second[160];
    char *lines[2] = {first, second};
    int total = stats_lines(&g_app, lines);
    for (int index = 0; index < total; index += 1) {
        printf("%s\n", lines[index]);
    }
    printf("END\n");
}

static void dispatch(char **tokens, int count) {
    const char *command = tokens[0];
    if (!is_known(command)) {
        printf("ERR UNKNOWN\n");
        return;
    }
    if (!g_app.initialized && strcmp(command, "INIT") != 0) {
        printf("ERR STATE\n");
        return;
    }
    if (strcmp(command, "INIT") == 0) {
        handle_init(tokens, count);
    } else if (strcmp(command, "BUILD") == 0) {
        handle_build(tokens, count);
    } else if (strcmp(command, "TRAIN") == 0) {
        handle_train(tokens, count);
    } else if (strcmp(command, "TURN") == 0) {
        handle_turn(tokens, count);
    } else if (strcmp(command, "MARCH") == 0) {
        handle_march(tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(tokens, count);
    } else {
        handle_stats(tokens, count);
    }
}

int main(void) {
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (is_quit(tokens, count)) {
            break;
        }
        dispatch(tokens, count);
    }
    return 0;
}
