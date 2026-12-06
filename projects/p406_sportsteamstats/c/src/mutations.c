#include "app.h"

static Game *find_game(Store *store, int gid, const char **err) {
    Game *game = store_find(store, gid);
    if (game == NULL) {
        *err = "ERR NO_ID";
        return NULL;
    }
    return game;
}

int mut_add(Store *store, char **argv, int argc, Entry *out, const char **err) {
    int gid = 0;
    char team[TEAM_LEN];
    long long goals = 0;
    long long assists = 0;
    long long shots = 0;
    long long poss = 0;
    Game game;
    if (argc != 7) {
        *err = "ERR SYNTAX";
        return 0;
    }
    if (!parse_positive(argv[1], &gid) || !parse_team(argv[2], team) ||
        !parse_nonneg(argv[3], &goals)) {
        *err = "ERR ARG";
        return 0;
    }
    if (!parse_nonneg(argv[4], &assists) || !parse_nonneg(argv[5], &shots) ||
        !parse_percent(argv[6], &poss)) {
        *err = "ERR ARG";
        return 0;
    }
    if (store_find(store, gid) != NULL) {
        *err = "ERR DUP_ID";
        return 0;
    }
    if (store_size(store) >= store->capacity) {
        *err = "ERR ARG";
        return 0;
    }
    game.gid = gid;
    snprintf(game.team, TEAM_LEN, "%s", team);
    game.goals = goals;
    game.assists = assists;
    game.shots = shots;
    game.possession = poss;
    store_insert(store, &game);
    snprintf(out->kind, sizeof(out->kind), "%s", "add");
    game_copy(&out->before, &game);
    out->extra = 0;
    return 1;
}

int mut_update(Store *store, char **argv, int argc, Entry *out, const char **err) {
    int gid = 0;
    const char *field = NULL;
    Game *game = NULL;
    long long value = 0;
    char team[TEAM_LEN];
    if (argc != 4) {
        *err = "ERR SYNTAX";
        return 0;
    }
    if (!parse_positive(argv[1], &gid)) {
        *err = "ERR ARG";
        return 0;
    }
    field = argv[2];
    if (!is_field(field)) {
        *err = "ERR ARG";
        return 0;
    }
    game = find_game(store, gid, err);
    if (game == NULL) {
        return 0;
    }
    snprintf(out->kind, sizeof(out->kind), "%s", "update");
    game_copy(&out->before, game);
    out->extra = 0;
    if (strcmp(field, "team") == 0) {
        if (!parse_team(argv[3], team)) {
            *err = "ERR ARG";
            return 0;
        }
        snprintf(game->team, TEAM_LEN, "%s", team);
        return 1;
    }
    if (strcmp(field, "possession") == 0) {
        if (!parse_percent(argv[3], &value)) {
            *err = "ERR ARG";
            return 0;
        }
        game->possession = value;
        return 1;
    }
    if (!parse_nonneg(argv[3], &value)) {
        *err = "ERR ARG";
        return 0;
    }
    if (strcmp(field, "goals") == 0) {
        game->goals = value;
    } else if (strcmp(field, "assists") == 0) {
        game->assists = value;
    } else {
        game->shots = value;
    }
    return 1;
}

int mut_delete(Store *store, char **argv, int argc, Entry *out, const char **err) {
    int gid = 0;
    Game removed;
    if (argc != 2) {
        *err = "ERR SYNTAX";
        return 0;
    }
    if (!parse_positive(argv[1], &gid)) {
        *err = "ERR ARG";
        return 0;
    }
    if (!store_remove(store, gid, &removed)) {
        *err = "ERR NO_ID";
        return 0;
    }
    snprintf(out->kind, sizeof(out->kind), "%s", "delete");
    game_copy(&out->before, &removed);
    out->extra = 0;
    return 1;
}

int mut_goal(Store *store, char **argv, int argc, Entry *out, const char **err) {
    int gid = 0;
    int amount = 0;
    Game *game = NULL;
    if (argc != 3) {
        *err = "ERR SYNTAX";
        return 0;
    }
    if (!parse_positive(argv[1], &gid) || !parse_positive(argv[2], &amount)) {
        *err = "ERR ARG";
        return 0;
    }
    game = find_game(store, gid, err);
    if (game == NULL) {
        return 0;
    }
    if (game->goals + amount > 1000000LL) {
        *err = "ERR ARG";
        return 0;
    }
    snprintf(out->kind, sizeof(out->kind), "%s", "goal");
    game_copy(&out->before, game);
    out->extra = amount;
    game->goals += amount;
    return 1;
}

int apply_add(Store *store, const Game *game) {
    if (store_find(store, game->gid) != NULL) {
        return 0;
    }
    return store_insert(store, game);
}

int apply_goal(Store *store, const Game *game, long long amount) {
    Game *target = store_find(store, game->gid);
    if (target == NULL) {
        return 0;
    }
    target->goals += amount;
    return 1;
}
