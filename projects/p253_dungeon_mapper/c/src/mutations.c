#include "app.h"

static const char *tile_id_copy(char *destination, const char *source) {
    if (strlen(source) >= MAX_ID) {
        return "ID";
    }
    strcpy(destination, source);
    return NULL;
}

const char *add_tile(State *state, const char *tile_id, int kind, int x, int y, int value) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    if (find_tile(state, tile_id) != NULL) {
        return "EXISTS";
    }
    if (state->current.tile_count >= MAX_TILES) {
        return "CAPACITY";
    }
    if (x < 0 || x >= state->current.w || y < 0 || y >= state->current.h) {
        return "RANGE";
    }
    if (value < 0 || value > 999) {
        return "RANGE";
    }
    if (position_owner(state, x, y) >= 0) {
        return "POS";
    }
    history_record(state);
    Tile *tile = &state->current.tiles[state->current.tile_count];
    error = tile_id_copy(tile->id, tile_id);
    if (error != NULL) {
        return error;
    }
    tile->kind = kind;
    tile->x = x;
    tile->y = y;
    tile->value = value;
    state->current.tile_count += 1;
    return NULL;
}

const char *edit_tile(State *state, const char *tile_id, int x, int y, int value) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    Tile *tile = find_tile(state, tile_id);
    if (tile == NULL) {
        return "MISSING";
    }
    if (x < 0 || x >= state->current.w || y < 0 || y >= state->current.h) {
        return "RANGE";
    }
    if (value < 0 || value > 999) {
        return "RANGE";
    }
    int owner = position_owner(state, x, y);
    if (owner >= 0 && strcmp(state->current.tiles[owner].id, tile_id) != 0) {
        return "POS";
    }
    history_record(state);
    tile->x = x;
    tile->y = y;
    tile->value = value;
    return NULL;
}

const char *delete_tile(State *state, const char *tile_id) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    int index = -1;
    for (int i = 0; i < state->current.tile_count; i += 1) {
        if (strcmp(state->current.tiles[i].id, tile_id) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return "MISSING";
    }
    history_record(state);
    for (int i = index; i + 1 < state->current.tile_count; i += 1) {
        state->current.tiles[i] = state->current.tiles[i + 1];
    }
    state->current.tile_count -= 1;
    int kept = 0;
    for (int i = 0; i < state->current.edge_count; i += 1) {
        Edge edge = state->current.edges[i];
        if (strcmp(edge.first, tile_id) != 0 && strcmp(edge.second, tile_id) != 0) {
            state->current.edges[kept] = edge;
            kept += 1;
        }
    }
    state->current.edge_count = kept;
    return NULL;
}

const char *link_tiles(State *state, const char *first, const char *second) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    if (find_tile(state, first) == NULL) {
        return "MISSING";
    }
    if (find_tile(state, second) == NULL) {
        return "MISSING";
    }
    if (strcmp(first, second) == 0) {
        return "DUP";
    }
    if (state->current.edge_count >= MAX_EDGES) {
        return "CAPACITY";
    }
    for (int i = 0; i < state->current.edge_count; i += 1) {
        Edge *edge = &state->current.edges[i];
        bool same = strcmp(edge->first, first) == 0 && strcmp(edge->second, second) == 0;
        bool swapped = strcmp(edge->first, second) == 0 && strcmp(edge->second, first) == 0;
        if (same || swapped) {
            return "DUP";
        }
    }
    history_record(state);
    Edge *edge = &state->current.edges[state->current.edge_count];
    error = tile_id_copy(edge->first, first);
    if (error != NULL) {
        return error;
    }
    error = tile_id_copy(edge->second, second);
    if (error != NULL) {
        return error;
    }
    state->current.edge_count += 1;
    return NULL;
}
