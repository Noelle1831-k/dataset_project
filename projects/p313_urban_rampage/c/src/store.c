#include "app.h"

void world_reset(World *world, int seed, int capacity, int heat_limit) {
    world->seed = seed;
    world->capacity = capacity;
    world->heat_limit = heat_limit;
    world->tick = 0;
    world->has_init = 1;
    world->count = 0;
}

void world_clear(World *world) {
    world_reset(world, 0, 0, 0);
    world->has_init = 0;
}

int world_size(const World *world) {
    return world->count;
}

District *world_find(World *world, int id) {
    int i = 0;
    while (i < world->count) {
        if (world->districts[i].id == id) {
            return &world->districts[i];
        }
        i += 1;
    }
    return NULL;
}

District *world_find_by_name(World *world, const char *name) {
    int i = 0;
    while (i < world->count) {
        if (strcmp(world->districts[i].name, name) == 0) {
            return &world->districts[i];
        }
        i += 1;
    }
    return NULL;
}

bool world_add(World *world, const District *node) {
    if (world->count >= world->capacity) {
        return false;
    }
    if (world->count >= MAX_DISTRICTS) {
        return false;
    }
    world->districts[world->count] = *node;
    world->count += 1;
    return true;
}

bool world_remove(World *world, int id) {
    int i = 0;
    while (i < world->count) {
        if (world->districts[i].id == id) {
            int j = i;
            while (j + 1 < world->count) {
                world->districts[j] = world->districts[j + 1];
                j += 1;
            }
            world->count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

int world_ordered(const World *world, District *out, int max_out) {
    int n = world->count;
    if (n > max_out) {
        n = max_out;
    }
    for (int i = 0; i < n; i += 1) {
        out[i] = world->districts[i];
    }
    for (int i = 1; i < n; i += 1) {
        District cur = out[i];
        int j = i - 1;
        while (j >= 0 && out[j].id > cur.id) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = cur;
    }
    return n;
}
