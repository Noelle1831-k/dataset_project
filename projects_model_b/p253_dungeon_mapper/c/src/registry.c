#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->tiles);
    free(registry->links);
    registry->tiles = NULL;
    registry->links = NULL;
    registry->tile_count = 0;
    registry->link_count = 0;
    registry->tile_cap = 0;
    registry->link_cap = 0;
}

void reg_reset(Registry *registry, int width, int height, int budget) {
    reg_free(registry);
    registry->active = true;
    registry->width = width;
    registry->height = height;
    registry->budget = budget;
    registry->used = 0;
}

int reg_find(const Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->tile_count; ++index) {
        if (strcmp(registry->tiles[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

int reg_remaining(const Registry *registry) {
    return registry->budget - registry->used;
}

bool reg_add(Registry *registry, const Tile *tile) {
    Tile *grown;
    int next_cap;
    if (registry->tile_count >= registry->tile_cap) {
        next_cap = registry->tile_cap == 0 ? 4 : registry->tile_cap * 2;
        grown = (Tile *)realloc(registry->tiles, sizeof(Tile) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        registry->tiles = grown;
        registry->tile_cap = next_cap;
    }
    registry->tiles[registry->tile_count] = *tile;
    registry->tile_count += 1;
    registry->used += dom_cost(tile);
    return true;
}

static bool reg_pair(const char *first, const char *second,
                     Link *out) {
    if (strcmp(first, second) <= 0) {
        snprintf(out->first, sizeof(out->first), "%s", first);
        snprintf(out->second, sizeof(out->second), "%s", second);
    } else {
        snprintf(out->first, sizeof(out->first), "%s", second);
        snprintf(out->second, sizeof(out->second), "%s", first);
    }
    return true;
}

bool reg_has_link(const Registry *registry, const char *first,
                  const char *second) {
    Link pair;
    int index;
    reg_pair(first, second, &pair);
    for (index = 0; index < registry->link_count; ++index) {
        if (strcmp(registry->links[index].first, pair.first) == 0 &&
            strcmp(registry->links[index].second, pair.second) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add_link(Registry *registry, const char *first, const char *second) {
    Link pair;
    Link *grown;
    int next_cap;
    if (reg_has_link(registry, first, second)) {
        return false;
    }
    if (registry->link_count >= registry->link_cap) {
        next_cap = registry->link_cap == 0 ? 4 : registry->link_cap * 2;
        grown = (Link *)realloc(registry->links, sizeof(Link) * (size_t)next_cap);
        if (grown == NULL) {
            return false;
        }
        registry->links = grown;
        registry->link_cap = next_cap;
    }
    reg_pair(first, second, &pair);
    registry->links[registry->link_count] = pair;
    registry->link_count += 1;
    return true;
}

int reg_degree(const Registry *registry, const char *id) {
    int total = 0;
    int index;
    for (index = 0; index < registry->link_count; ++index) {
        if (strcmp(registry->links[index].first, id) == 0 ||
            strcmp(registry->links[index].second, id) == 0) {
            ++total;
        }
    }
    return total;
}

RemoveResult reg_remove(Registry *registry, const char *id) {
    RemoveResult result;
    int index = reg_find(registry, id);
    int read_index;
    int write_index = 0;
    result.cost = 0;
    result.removed = 0;
    if (index < 0) {
        return result;
    }
    result.cost = dom_cost(&registry->tiles[index]);
    for (read_index = index; read_index + 1 < registry->tile_count; ++read_index) {
        registry->tiles[read_index] = registry->tiles[read_index + 1];
    }
    registry->tile_count -= 1;
    for (read_index = 0; read_index < registry->link_count; ++read_index) {
        if (strcmp(registry->links[read_index].first, id) == 0 ||
            strcmp(registry->links[read_index].second, id) == 0) {
            result.removed += 1;
        } else {
            if (write_index != read_index) {
                registry->links[write_index] = registry->links[read_index];
            }
            write_index += 1;
        }
    }
    registry->link_count = write_index;
    registry->used -= result.cost;
    return result;
}

RegistryState reg_snapshot(const Registry *registry) {
    RegistryState state;
    memset(&state, 0, sizeof(state));
    state.width = registry->width;
    state.height = registry->height;
    state.budget = registry->budget;
    state.used = registry->used;
    state.tile_count = registry->tile_count;
    state.link_count = registry->link_count;
    if (registry->tile_count > 0) {
        state.tiles = (Tile *)malloc(sizeof(Tile) * (size_t)registry->tile_count);
        if (state.tiles != NULL) {
            memcpy(state.tiles, registry->tiles,
                   sizeof(Tile) * (size_t)registry->tile_count);
        } else {
            state.tile_count = 0;
        }
    }
    if (registry->link_count > 0) {
        state.links = (Link *)malloc(sizeof(Link) * (size_t)registry->link_count);
        if (state.links != NULL) {
            memcpy(state.links, registry->links,
                   sizeof(Link) * (size_t)registry->link_count);
        } else {
            state.link_count = 0;
        }
    }
    return state;
}

void reg_restore(Registry *registry, RegistryState *state) {
    free(registry->tiles);
    free(registry->links);
    registry->active = true;
    registry->width = state->width;
    registry->height = state->height;
    registry->budget = state->budget;
    registry->used = state->used;
    registry->tiles = state->tiles;
    registry->tile_count = state->tile_count;
    registry->tile_cap = state->tile_count;
    registry->links = state->links;
    registry->link_count = state->link_count;
    registry->link_cap = state->link_count;
    state->tiles = NULL;
    state->links = NULL;
    state->tile_count = 0;
    state->link_count = 0;
}

void reg_state_free(RegistryState *state) {
    free(state->tiles);
    free(state->links);
    state->tiles = NULL;
    state->links = NULL;
    state->tile_count = 0;
    state->link_count = 0;
}
