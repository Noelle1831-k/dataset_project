#include "app.h"

static int distance_to(const Entity *entity, const Ship *ship) {
    int dx = entity->x - ship->x;
    int dy = entity->y - ship->y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx > dy ? dx : dy;
}

static void retaliate(GameState *state) {
    int incoming = 0;
    int index = 0;
    while (index < state->entity_count) {
        Entity *entity = &state->entities[index];
        if (entity->kind != 'E' || entity->hp <= 0 || entity->threat <= 0) {
            index += 1;
            continue;
        }
        if (distance_to(entity, &state->ship) <= 5) {
            int hit = entity->threat;
            incoming += hit;
            int absorbed = state->ship.shield < hit ? state->ship.shield : hit;
            state->ship.shield -= absorbed;
            state->ship.hull -= hit - absorbed;
            if (state->ship.hull < 0) {
                state->ship.hull = 0;
            }
        }
        index += 1;
    }
    state->damage += incoming;
}

static void advance(GameState *state) {
    state->tick += 1;
    retaliate(state);
}

void mutations_init_game(GameState *state, int hull, int energy, int shield_value, int laser) {
    store_make_state(state, hull, energy, shield_value, laser);
}

const char *mutations_spawn(GameState *state, char kind, const char *entity_id,
                            int x_value, int y_value, int hp, int threat) {
    if (store_ship_down(state)) {
        return "SHIP_DOWN";
    }
    if (store_find_index(state, entity_id) >= 0) {
        return "DUP";
    }
    if (kind == 'E') {
        if (hp < 1 || hp > 100 || threat < 0 || threat > 20) {
            return "DOMAIN";
        }
    } else if (kind == 'O') {
        if (hp < 1 || hp > 20 || threat != 0) {
            return "DOMAIN";
        }
    } else if (hp < 1 || hp > 10 || threat < 1 || threat > 3) {
        return "DOMAIN";
    }
    if (state->entity_count >= MAX_ENTITIES) {
        return "CAP";
    }
    history_push(state);
    store_add_entity(state, kind, entity_id, x_value, y_value, hp, threat);
    return NULL;
}

int mutations_fire(GameState *state, const char *entity_id, int power, FireResult *result) {
    memset(result, 0, sizeof(FireResult));
    if (store_ship_down(state)) {
        strcpy(result->err, "SHIP_DOWN");
        return 0;
    }
    int index = store_find_index(state, entity_id);
    if (index < 0) {
        strcpy(result->err, "NO_TARGET");
        return 0;
    }
    Entity *target = &state->entities[index];
    if (target->kind != 'E') {
        strcpy(result->err, "NO_TARGET");
        return 0;
    }
    int cost = power * 2;
    if (state->ship.energy < cost) {
        strcpy(result->err, "ENERGY");
        return 0;
    }
    history_push(state);
    state->ship.energy -= cost;
    int damage = state->ship.laser * power + 2;
    target->hp -= damage;
    int killed = target->hp <= 0;
    int remaining = target->hp;
    if (killed) {
        state->score += target->max_hp * 5 + target->threat * 10 + state->tick;
        state->kills += 1;
        store_remove_index(state, index);
    }
    advance(state);
    result->ok = 1;
    result->damage = damage;
    result->hp = killed ? 0 : remaining;
    result->killed = killed;
    return 1;
}

int mutations_move(GameState *state, int dx, int dy, MoveResult *result) {
    memset(result, 0, sizeof(MoveResult));
    if (store_ship_down(state)) {
        strcpy(result->err, "SHIP_DOWN");
        return 0;
    }
    int nx = state->ship.x + dx;
    int ny = state->ship.y + dy;
    if (nx < -100 || nx > 100 || ny < -100 || ny > 100) {
        strcpy(result->err, "BOUNDS");
        return 0;
    }
    Entity *occupant = store_find_at(state, nx, ny);
    if (occupant != NULL && occupant->kind != 'P') {
        strcpy(result->err, "BLOCKED");
        return 0;
    }
    history_push(state);
    if (occupant != NULL) {
        result->collected = 1;
        strcpy(result->collected_id, occupant->id);
        int amount = occupant->hp;
        int mode = occupant->threat;
        if (mode == 1) {
            state->ship.laser += amount;
            if (state->ship.laser > LASER_CAP) {
                state->ship.laser = LASER_CAP;
            }
        } else if (mode == 2) {
            state->ship.shield += amount;
            if (state->ship.shield > SHIELD_CAP) {
                state->ship.shield = SHIELD_CAP;
            }
        } else {
            state->ship.energy += amount;
            if (state->ship.energy > state->ship.max_energy) {
                state->ship.energy = state->ship.max_energy;
            }
        }
        state->score += amount * 5;
        store_remove_index(state, store_find_index(state, result->collected_id));
    }
    state->ship.x = nx;
    state->ship.y = ny;
    advance(state);
    result->ok = 1;
    result->x = nx;
    result->y = ny;
    return 1;
}

const char *mutations_raise_shield(GameState *state, int amount) {
    if (store_ship_down(state)) {
        return "SHIP_DOWN";
    }
    if (state->ship.shield + amount > SHIELD_CAP) {
        return "CAP";
    }
    if (state->ship.energy < amount * 2) {
        return "ENERGY";
    }
    history_push(state);
    state->ship.energy -= amount * 2;
    state->ship.shield += amount;
    advance(state);
    return NULL;
}
