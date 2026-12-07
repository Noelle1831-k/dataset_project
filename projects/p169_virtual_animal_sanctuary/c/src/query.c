#include "app.h"

int matches_zone(const Animal *animal, char zone) {
    if (zone == '*') {
        return 1;
    }
    return animal->zone == zone;
}

int collect(const State *state, char zone, int *indexes) {
    int total = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (matches_zone(&state->animals[i], zone)) {
            indexes[total] = i;
            total += 1;
        }
    }
    for (int i = 1; i < total; i += 1) {
        int key = indexes[i];
        int j = i - 1;
        while (j >= 0 &&
               strcmp(state->animals[indexes[j]].id, state->animals[key].id) > 0) {
            indexes[j + 1] = indexes[j];
            j -= 1;
        }
        indexes[j + 1] = key;
    }
    return total;
}

void list_animals(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 2) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    char selected_zone = '*';
    if (strcmp(tokens[1], "*") != 0) {
        int zone_index = parse_zone(tokens[1]);
        if (zone_index < 0) {
            buf_add(out, cap, "ERR ZONE");
            return;
        }
        selected_zone = (char)('A' + zone_index);
    }
    int indexes[MAX_ANIMALS];
    int total = collect(state, selected_zone, indexes);
    buf_add(out, cap, "LIST ");
    buf_add_int(out, cap, total);
    for (int i = 0; i < total; i += 1) {
        const Animal *animal = &state->animals[indexes[i]];
        buf_add(out, cap, "\n");
        buf_add(out, cap, animal->id);
        buf_add(out, cap, " ");
        buf_add(out, cap, animal->species);
        buf_add(out, cap, " ");
        buf_add_int(out, cap, animal->age);
        buf_add(out, cap, " ");
        buf_add_int(out, cap, animal->health);
        buf_add(out, cap, " ");
        char zone_text[2];
        zone_text[0] = animal->zone;
        zone_text[1] = '\0';
        buf_add(out, cap, zone_text);
        buf_add(out, cap, " ");
        buf_add_int(out, cap, wellness(animal));
    }
}

int zone_count(const State *state, char zone) {
    int total = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (state->animals[i].zone == zone) {
            total += 1;
        }
    }
    return total;
}

int healthy_count(const State *state, int threshold) {
    int total = 0;
    for (int i = 0; i < state->count; i += 1) {
        if (state->animals[i].health >= threshold) {
            total += 1;
        }
    }
    return total;
}

int population(const State *state) {
    return state->count;
}
