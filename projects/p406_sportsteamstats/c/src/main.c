#include "app.h"

static void handle_add(App *app, char **argv, int argc) {
    Entry entry;
    const char *err = NULL;
    if (!mut_add(&app->store, argv, argc, &entry, &err)) {
        printf("%s\n", err);
        return;
    }
    history_record(app, &entry);
    printf("OK ADD\n");
}

static void handle_update(App *app, char **argv, int argc) {
    Entry entry;
    const char *err = NULL;
    if (!mut_update(&app->store, argv, argc, &entry, &err)) {
        printf("%s\n", err);
        return;
    }
    history_record(app, &entry);
    printf("OK UPDATE\n");
}

static void handle_delete(App *app, char **argv, int argc) {
    Entry entry;
    const char *err = NULL;
    if (!mut_delete(&app->store, argv, argc, &entry, &err)) {
        printf("%s\n", err);
        return;
    }
    history_record(app, &entry);
    printf("OK DELETE\n");
}

static void handle_goal(App *app, char **argv, int argc) {
    Entry entry;
    const char *err = NULL;
    if (!mut_goal(&app->store, argv, argc, &entry, &err)) {
        printf("%s\n", err);
        return;
    }
    history_record(app, &entry);
    printf("OK GOAL\n");
}

static void handle_query(App *app, char **argv, int argc) {
    int gid = 0;
    Game *game = NULL;
    char text[256];
    if (argc != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_positive(argv[1], &gid)) {
        printf("ERR ARG\n");
        return;
    }
    game = store_find(&app->store, gid);
    if (game == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    analytics_format_game(game, text, (int)sizeof(text));
    printf("%s\n", text);
}

static void handle_top(App *app, char **argv, int argc) {
    long long k = 0;
    long long floor = 0;
    Game *rows = NULL;
    int count = 0;
    int shown = 0;
    int i = 0;
    char text[256];
    if (argc < 2 || argc > 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(argv[1], &k) || k <= 0) {
        printf("ERR ARG\n");
        return;
    }
    if (argc == 3) {
        if (!parse_nonneg(argv[2], &floor)) {
            printf("ERR ARG\n");
            return;
        }
    }
    count = query_filter_min_goals(&app->store, floor, &rows);
    if (count == 0) {
        printf("TOP empty\n");
        return;
    }
    shown = rank_top(rows, count, (int)k);
    for (i = 0; i < shown; i += 1) {
        analytics_format_rank(i + 1, &rows[i], text, (int)sizeof(text));
        printf("%s\n", text);
    }
    free(rows);
}

static void handle_stats(App *app, char **argv, int argc) {
    char team[TEAM_LEN];
    char text[512];
    const Game *rows = NULL;
    int count = 0;
    Game *owned = NULL;
    int scoped = 0;
    snprintf(team, TEAM_LEN, "%s", "");
    if (argc > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (argc == 2) {
        if (!parse_team(argv[1], team)) {
            printf("ERR ARG\n");
            return;
        }
        scoped = 1;
        count = query_filter_team(&app->store, team, &owned);
        rows = owned;
    } else {
        rows = app->store.items;
        count = app->store.count;
    }
    analytics_format_stats(rows, count, team, scoped, text, (int)sizeof(text));
    printf("%s\n", text);
    free(owned);
}

static void handle_undo(App *app, char **argv, int argc) {
    int gid = 0;
    const char *err = NULL;
    (void)argv;
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!history_rollback(app, &gid, &err)) {
        printf("%s\n", err);
        return;
    }
    printf("OK UNDO %d\n", gid);
}

static int dispatch(App *app, const char *line) {
    char scratch[SCRATCH_LEN];
    char *tokens[MAX_TOKENS];
    int argc = 0;
    const char *name = NULL;
    argc = tokenize(line, scratch, tokens, MAX_TOKENS);
    if (argc == 0) {
        return 1;
    }
    name = tokens[0];
    if (strcmp(name, "QUIT") == 0) {
        return 0;
    }
    if (!is_command(name)) {
        printf("ERR SYNTAX\n");
        return 1;
    }
    if (strcmp(name, "ADD") == 0) {
        handle_add(app, tokens, argc);
    } else if (strcmp(name, "UPDATE") == 0) {
        handle_update(app, tokens, argc);
    } else if (strcmp(name, "DELETE") == 0) {
        handle_delete(app, tokens, argc);
    } else if (strcmp(name, "GOAL") == 0) {
        handle_goal(app, tokens, argc);
    } else if (strcmp(name, "QUERY") == 0) {
        handle_query(app, tokens, argc);
    } else if (strcmp(name, "TOP") == 0) {
        handle_top(app, tokens, argc);
    } else if (strcmp(name, "STATS") == 0) {
        handle_stats(app, tokens, argc);
    } else if (strcmp(name, "UNDO") == 0) {
        handle_undo(app, tokens, argc);
    }
    return 1;
}

int main(void) {
    App app;
    char line[1024];
    store_init(&app.store, MAX_GAMES);
    history_init(&app.history, 512);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (!dispatch(&app, line)) {
            break;
        }
    }
    history_free(&app.history);
    store_free(&app.store);
    return 0;
}
