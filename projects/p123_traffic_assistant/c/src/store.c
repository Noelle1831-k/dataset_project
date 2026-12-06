#include "app.h"

static int compare_roads(const void *left, const void *right) {
    const Road *road_left = *(Road * const *)left;
    const Road *road_right = *(Road * const *)right;
    return strcmp(road_left->id, road_right->id);
}

void state_init(State *state) {
    memset(state, 0, sizeof(State));
}

Road road_make(const char *id, const char *a, const char *b,
               long long length, long long quality) {
    Road road;
    memset(&road, 0, sizeof(Road));
    strncpy(road.id, id, MAX_ID);
    strncpy(road.a, a, MAX_ID);
    strncpy(road.b, b, MAX_ID);
    road.length = length;
    road.quality = quality;
    road.used = 1;
    return road;
}

Road *road_find(State *state, const char *id) {
    int index;
    for (index = 0; index < MAX_ROADS; index += 1) {
        if (state->roads[index].used && strcmp(state->roads[index].id, id) == 0) {
            return &state->roads[index];
        }
    }
    return NULL;
}

int road_store(State *state, const Road *road) {
    int index;
    int free_slot = -1;
    for (index = 0; index < MAX_ROADS; index += 1) {
        if (state->roads[index].used) {
            if (strcmp(state->roads[index].id, road->id) == 0) {
                state->roads[index] = *road;
                state->roads[index].used = 1;
                return 1;
            }
        } else if (free_slot < 0) {
            free_slot = index;
        }
    }
    if (free_slot < 0) {
        return 0;
    }
    state->roads[free_slot] = *road;
    state->roads[free_slot].used = 1;
    state->road_count += 1;
    return 1;
}

int road_remove(State *state, const char *id) {
    Road *road = road_find(state, id);
    if (road == NULL) {
        return 0;
    }
    road->used = 0;
    state->road_count -= 1;
    return 1;
}

int road_collect(State *state, Road **rows) {
    int count = 0;
    int index;
    for (index = 0; index < MAX_ROADS; index += 1) {
        if (state->roads[index].used) {
            rows[count] = &state->roads[index];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Road *), compare_roads);
    return count;
}

int road_incident(State *state, const char *node, Road **rows) {
    int count = 0;
    int index;
    for (index = 0; index < MAX_ROADS; index += 1) {
        Road *road = &state->roads[index];
        if (!road->used) {
            continue;
        }
        if (strcmp(road->a, node) == 0 || strcmp(road->b, node) == 0) {
            rows[count] = road;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Road *), compare_roads);
    return count;
}

int node_exists(State *state, const char *node) {
    int index;
    for (index = 0; index < MAX_ROADS; index += 1) {
        Road *road = &state->roads[index];
        if (road->used &&
            (strcmp(road->a, node) == 0 || strcmp(road->b, node) == 0)) {
            return 1;
        }
    }
    return 0;
}

int road_count(State *state) {
    return state->road_count;
}
