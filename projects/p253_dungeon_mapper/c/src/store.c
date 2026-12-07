#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
    state->current.ready = 0;
    state->current.w = 0;
    state->current.h = 0;
    state->current.tile_count = 0;
    state->current.edge_count = 0;
    state->history_count = 0;
}

const char *ensure_ready(const State *state) {
    if (!state->current.ready) {
        return "NOINIT";
    }
    return NULL;
}

void init_state(State *state, int w, int h) {
    MapState *map = &state->current;
    map->ready = 1;
    map->w = w;
    map->h = h;
    map->tile_count = 0;
    map->edge_count = 0;
    state->history_count = 0;
}

Tile *find_tile(State *state, const char *tile_id) {
    for (int i = 0; i < state->current.tile_count; i += 1) {
        if (strcmp(state->current.tiles[i].id, tile_id) == 0) {
            return &state->current.tiles[i];
        }
    }
    return NULL;
}

int position_owner(const State *state, int x, int y) {
    for (int i = 0; i < state->current.tile_count; i += 1) {
        if (state->current.tiles[i].x == x && state->current.tiles[i].y == y) {
            return i;
        }
    }
    return -1;
}

void snapshot_map(const State *state, MapState *snap) {
    *snap = state->current;
}

void restore_map(State *state, const MapState *snap) {
    state->current = *snap;
}
