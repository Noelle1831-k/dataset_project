#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void store_create(GameState *state, int planets) {
    memset(state, 0, sizeof(GameState));
    state->planet_count = planets;
    state->ship_count = 0;
    state->initialized = 1;
}

int store_capacity(const GameState *state) {
    return state->planet_count * 8;
}

int store_planet_value(int planet, int planet_count) {
    if (planet_count <= 0) {
        return 0;
    }
    return ((planet * planet + 3 * planet + 7) % 11) + 1;
}

Ship *store_find(GameState *state, int ship_id) {
    int index = 0;
    while (index < state->ship_count) {
        if (state->ships[index].id == ship_id) {
            return &state->ships[index];
        }
        index += 1;
    }
    return NULL;
}

const Ship *store_find_const(const GameState *state, int ship_id) {
    int index = 0;
    while (index < state->ship_count) {
        if (state->ships[index].id == ship_id) {
            return &state->ships[index];
        }
        index += 1;
    }
    return NULL;
}

int store_alive_count(const GameState *state) {
    int total = 0;
    int index = 0;
    while (index < state->ship_count) {
        if (state->ships[index].alive == 1) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

void store_add_ship(GameState *state, const Ship *ship) {
    if (state->ship_count >= MAX_SHIPS) {
        return;
    }
    state->ships[state->ship_count] = *ship;
    state->ship_count += 1;
}

int store_ship_ids_at(const GameState *state, int planet, int *ids, int capacity) {
    int count = 0;
    int index = 0;
    while (index < state->ship_count) {
        const Ship *ship = &state->ships[index];
        if (ship->alive == 1 && ship->planet == planet && count < capacity) {
            ids[count] = ship->id;
            count += 1;
        }
        index += 1;
    }
    qsort(ids, (size_t)count, sizeof(int), compare_ints);
    return count;
}
