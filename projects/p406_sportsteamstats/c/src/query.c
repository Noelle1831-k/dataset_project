#include "app.h"

int query_filter_min_goals(Store *store, long long floor, Game **rows_out) {
    int i = 0;
    int count = 0;
    Game *rows = NULL;
    *rows_out = NULL;
    if (store->count <= 0) {
        return 0;
    }
    rows = (Game *)malloc(sizeof(Game) * (size_t)store->count);
    if (rows == NULL) {
        return 0;
    }
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].goals >= floor) {
            game_copy(&rows[count], &store->items[i]);
            count += 1;
        }
    }
    if (count == 0) {
        free(rows);
        return 0;
    }
    *rows_out = rows;
    return count;
}

int query_filter_team(Store *store, const char *team, Game **rows_out) {
    int i = 0;
    int count = 0;
    Game *rows = NULL;
    *rows_out = NULL;
    if (store->count <= 0) {
        return 0;
    }
    rows = (Game *)malloc(sizeof(Game) * (size_t)store->count);
    if (rows == NULL) {
        return 0;
    }
    for (i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].team, team) == 0) {
            game_copy(&rows[count], &store->items[i]);
            count += 1;
        }
    }
    if (count == 0) {
        free(rows);
        return 0;
    }
    *rows_out = rows;
    return count;
}

int query_filter_range(Store *store, int low, int high, Game **rows_out) {
    int i = 0;
    int count = 0;
    Game *rows = NULL;
    *rows_out = NULL;
    if (store->count <= 0) {
        return 0;
    }
    rows = (Game *)malloc(sizeof(Game) * (size_t)store->count);
    if (rows == NULL) {
        return 0;
    }
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].gid < low || store->items[i].gid > high) {
            continue;
        }
        game_copy(&rows[count], &store->items[i]);
        count += 1;
    }
    if (count == 0) {
        free(rows);
        return 0;
    }
    *rows_out = rows;
    return count;
}

long long query_total_goals(Store *store, const char *team) {
    int i = 0;
    long long total = 0;
    for (i = 0; i < store->count; i += 1) {
        if (team != NULL && team[0] != '\0' &&
            strcmp(store->items[i].team, team) != 0) {
            continue;
        }
        total += store->items[i].goals;
    }
    return total;
}
