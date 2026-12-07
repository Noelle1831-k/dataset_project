#include "app.h"

const char *score_report(State *state, char *output, size_t size) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    TileRef refs[MAX_TILES];
    int total = 0;
    error = filter_tiles(state, 0, refs, &total);
    if (error != NULL) {
        return error;
    }
    int tile_total = 0;
    for (int i = 0; i < total; i += 1) {
        tile_total += tile_points(refs[i].tile);
    }
    int components = 0;
    int largest = 0;
    error = component_stats(state, &components, &largest);
    if (error != NULL) {
        return error;
    }
    int links = state->current.edge_count;
    int points = tile_total + 3 * links + 5 * largest;
    snprintf(output, size,
             "SCORE %d tiles=%d links=%d components=%d largest=%d",
             points, total, links, components, largest);
    return NULL;
}

const char *stats_report(State *state, char *output, size_t size) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    TileRef refs[MAX_TILES];
    int total = 0;
    error = filter_tiles(state, 0, refs, &total);
    if (error != NULL) {
        return error;
    }
    int counts[4] = {0, 0, 0, 0};
    int value_total = 0;
    int value_max = 0;
    for (int i = 0; i < total; i += 1) {
        const Tile *tile = refs[i].tile;
        if (tile->kind >= 1 && tile->kind <= 4) {
            counts[tile->kind - 1] += 1;
        }
        value_total += tile->value;
        if (tile->value > value_max) {
            value_max = tile->value;
        }
    }
    int mean = total > 0 ? value_total / total : 0;
    int components = 0;
    int largest = 0;
    error = component_stats(state, &components, &largest);
    if (error != NULL) {
        return error;
    }
    int links = state->current.edge_count;
    snprintf(output, size,
             "STATS tiles=%d value=%d mean=%d max=%d rooms=%d corridors=%d traps=%d treasures=%d links=%d components=%d largest=%d",
             total, value_total, mean, value_max, counts[0], counts[1], counts[2],
             counts[3], links, components, largest);
    return NULL;
}
