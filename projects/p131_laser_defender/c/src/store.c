#include "app.h"

void store_make_state(GameState *state, int hull, int energy, int shield_value, int laser) {
    state->ship.hull = hull;
    state->ship.max_hull = hull;
    state->ship.energy = energy;
    state->ship.max_energy = energy;
    state->ship.shield = shield_value;
    state->ship.laser = laser;
    state->ship.x = 0;
    state->ship.y = 0;
    state->entity_count = 0;
    state->tick = 0;
    state->score = 0;
    state->kills = 0;
    state->damage = 0;
    state->history_count = 0;
}

int store_find_index(const GameState *state, const char *entity_id) {
    int index = 0;
    while (index < state->entity_count) {
        if (strcmp(state->entities[index].id, entity_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Entity *store_find_at(GameState *state, int x_value, int y_value) {
    int index = 0;
    while (index < state->entity_count) {
        Entity *entity = &state->entities[index];
        if (entity->x == x_value && entity->y == y_value) {
            return entity;
        }
        index += 1;
    }
    return NULL;
}

int store_add_entity(GameState *state, char kind, const char *entity_id,
                     int x_value, int y_value, int hp, int threat) {
    if (state->entity_count >= MAX_ENTITIES) {
        return 0;
    }
    Entity *entity = &state->entities[state->entity_count];
    strcpy(entity->id, entity_id);
    entity->kind = kind;
    entity->x = x_value;
    entity->y = y_value;
    entity->hp = hp;
    entity->max_hp = hp;
    entity->threat = threat;
    state->entity_count += 1;
    return 1;
}

int store_remove_index(GameState *state, int index) {
    if (index < 0 || index >= state->entity_count) {
        return 0;
    }
    int move_count = state->entity_count - index - 1;
    if (move_count > 0) {
        memmove(&state->entities[index], &state->entities[index + 1],
                (size_t)move_count * sizeof(Entity));
    }
    state->entity_count -= 1;
    return 1;
}

int store_count_kind(const GameState *state, char kind) {
    int total = 0;
    int index = 0;
    while (index < state->entity_count) {
        if (state->entities[index].kind == kind) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

int store_ship_down(const GameState *state) {
    return state->ship.hull <= 0;
}
