#include "app.h"

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

void rescue(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 5 && ntok != 6) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    const char *animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int species = parse_species(tokens[2]);
    if (species < 0) {
        buf_add(out, cap, "ERR SPECIES");
        return;
    }
    int age = 0;
    int health = 0;
    if (!parse_range(tokens[3], 0, 40, &age) ||
        !parse_range(tokens[4], 0, 100, &health)) {
        buf_add(out, cap, "ERR RANGE");
        return;
    }
    int zone_index = 0;
    if (ntok == 6) {
        zone_index = parse_zone(tokens[5]);
        if (zone_index < 0) {
            buf_add(out, cap, "ERR ZONE");
            return;
        }
    }
    if (find_index(state, animal_id) >= 0) {
        buf_add(out, cap, "ERR EXISTS");
        return;
    }
    if (state->count >= state->capacity) {
        buf_add(out, cap, "ERR FULL");
        return;
    }
    Animal animal;
    memset(&animal, 0, sizeof(animal));
    strcpy(animal.id, animal_id);
    strcpy(animal.species, species_name(species));
    animal.zone = (char)('A' + zone_index);
    animal.age = age;
    animal.health = health;
    animal.food = 0;
    char label[32];
    snprintf(label, sizeof(label), "RESCUE %s", animal_id);
    record(state, label);
    add_animal(state, &animal);
    state->steps += 1;
    buf_add(out, cap, "OK RESCUE ");
    buf_add(out, cap, animal_id);
}

void care(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 4) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    const char *animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int delta = 0;
    int units = 0;
    if (!parse_range(tokens[2], -50, 50, &delta) ||
        !parse_range(tokens[3], 0, 100, &units)) {
        buf_add(out, cap, "ERR RANGE");
        return;
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == NULL) {
        buf_add(out, cap, "ERR NO_ANIMAL");
        return;
    }
    if (units > state->food) {
        buf_add(out, cap, "ERR NO_FOOD");
        return;
    }
    char label[32];
    snprintf(label, sizeof(label), "CARE %s", animal_id);
    record(state, label);
    animal->health = clamp_value(animal->health + delta, 0, 100);
    animal->food = clamp_value(animal->food + units, 0, 100);
    state->food -= units;
    state->steps += 1;
    buf_add(out, cap, "OK CARE ");
    buf_add(out, cap, animal_id);
    buf_add(out, cap, " ");
    buf_add_int(out, cap, animal->health);
    buf_add(out, cap, " ");
    buf_add_int(out, cap, state->food);
}

void move_animal(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 3) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    const char *animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int zone_index = parse_zone(tokens[2]);
    if (zone_index < 0) {
        buf_add(out, cap, "ERR ZONE");
        return;
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == NULL) {
        buf_add(out, cap, "ERR NO_ANIMAL");
        return;
    }
    char label[32];
    snprintf(label, sizeof(label), "MOVE %s", animal_id);
    record(state, label);
    animal->zone = (char)('A' + zone_index);
    state->steps += 1;
    buf_add(out, cap, "OK MOVE ");
    buf_add(out, cap, animal_id);
    buf_add(out, cap, " ");
    buf_add(out, cap, tokens[2]);
}

void release_animal(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    if (ntok != 2) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    const char *animal_id = tokens[1];
    if (!valid_id(animal_id)) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    Animal *animal = find_animal(state, animal_id);
    if (animal == NULL) {
        buf_add(out, cap, "ERR NO_ANIMAL");
        return;
    }
    char species[16];
    strcpy(species, animal->species);
    char label[32];
    snprintf(label, sizeof(label), "RELEASE %s", animal_id);
    record(state, label);
    Animal removed;
    remove_animal(state, find_index(state, animal_id), &removed);
    state->released += 1;
    state->steps += 1;
    buf_add(out, cap, "OK RELEASE ");
    buf_add(out, cap, animal_id);
    buf_add(out, cap, " ");
    buf_add(out, cap, species);
}
