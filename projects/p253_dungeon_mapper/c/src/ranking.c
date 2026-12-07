#include "app.h"

int tile_points(const Tile *tile) {
    int value = tile->value;
    int kind = tile->kind;
    if (kind == 1) {
        return 8 + value;
    }
    if (kind == 2) {
        return 5 + value / 2;
    }
    if (kind == 3) {
        return -(6 + value);
    }
    if (kind == 4) {
        return 12 + value * 2;
    }
    return 0;
}

static int compare_rank(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->points != b->points) {
        return b->points - a->points;
    }
    return strcmp(a->id, b->id);
}

const char *rank_tiles(State *state, int k, int kind, RankItem *items, int *count) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    if (k < 1 || k > MAX_TILES) {
        return "LIMIT";
    }
    TileRef refs[MAX_TILES];
    int total = 0;
    error = filter_tiles(state, kind, refs, &total);
    if (error != NULL) {
        return error;
    }
    for (int i = 0; i < total; i += 1) {
        strcpy(items[i].id, refs[i].id);
        items[i].points = tile_points(refs[i].tile);
    }
    qsort(items, (size_t)total, sizeof(RankItem), compare_rank);
    if (total > k) {
        total = k;
    }
    *count = total;
    return NULL;
}

const char *format_top(State *state, int k, int kind, char *output, size_t size) {
    RankItem items[MAX_TILES];
    int total = 0;
    const char *error = rank_tiles(state, k, kind, items, &total);
    if (error != NULL) {
        return error;
    }
    if (total == 0) {
        snprintf(output, size, "TOP 0");
        return NULL;
    }
    int pos = snprintf(output, size, "TOP %d", total);
    for (int i = 0; i < total; i += 1) {
        if (pos < (int)size) {
            pos += snprintf(output + pos, size - (size_t)pos, " %s:%d", items[i].id, items[i].points);
        }
    }
    return NULL;
}
