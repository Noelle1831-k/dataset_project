#include "app.h"

static int compare_refs(const void *left, const void *right) {
    const TileRef *a = (const TileRef *)left;
    const TileRef *b = (const TileRef *)right;
    return strcmp(a->id, b->id);
}

const char *filter_tiles(State *state, int kind, TileRef *refs, int *count) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    int total = 0;
    for (int i = 0; i < state->current.tile_count; i += 1) {
        const Tile *tile = &state->current.tiles[i];
        if (kind == 0 || tile->kind == kind) {
            refs[total].id = tile->id;
            refs[total].tile = tile;
            total += 1;
        }
    }
    qsort(refs, (size_t)total, sizeof(TileRef), compare_refs);
    *count = total;
    return NULL;
}

const char *component_stats(State *state, int *components, int *largest) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    int total = state->current.tile_count;
    if (total == 0) {
        *components = 0;
        *largest = 0;
        return NULL;
    }
    bool adjacency[MAX_TILES][MAX_TILES];
    for (int i = 0; i < total; i += 1) {
        for (int j = 0; j < total; j += 1) {
            adjacency[i][j] = false;
        }
    }
    for (int e = 0; e < state->current.edge_count; e += 1) {
        int left = -1;
        int right = -1;
        for (int i = 0; i < total; i += 1) {
            if (strcmp(state->current.tiles[i].id, state->current.edges[e].first) == 0) {
                left = i;
            }
            if (strcmp(state->current.tiles[i].id, state->current.edges[e].second) == 0) {
                right = i;
            }
        }
        if (left >= 0 && right >= 0) {
            adjacency[left][right] = true;
            adjacency[right][left] = true;
        }
    }
    bool seen[MAX_TILES];
    for (int i = 0; i < total; i += 1) {
        seen[i] = false;
    }
    int component_count = 0;
    int largest_size = 0;
    for (int start = 0; start < total; start += 1) {
        if (seen[start]) {
            continue;
        }
        component_count += 1;
        int size = 0;
        int stack[MAX_TILES];
        int top = 0;
        stack[top] = start;
        top += 1;
        seen[start] = true;
        while (top > 0) {
            top -= 1;
            int current = stack[top];
            size += 1;
            for (int next = 0; next < total; next += 1) {
                if (adjacency[current][next] && !seen[next]) {
                    seen[next] = true;
                    stack[top] = next;
                    top += 1;
                }
            }
        }
        if (size > largest_size) {
            largest_size = size;
        }
    }
    *components = component_count;
    *largest = largest_size;
    return NULL;
}
