#include "app.h"

static int bite_damage(const char *kind) {
    if (strcmp(kind, "GRUNT") == 0) {
        return 3;
    }
    if (strcmp(kind, "SWARM") == 0) {
        return 1;
    }
    if (strcmp(kind, "BRUTE") == 0) {
        return 8;
    }
    if (strcmp(kind, "ELITE") == 0) {
        return 5;
    }
    return 0;
}

static int lookup_weapon(const char *name, int *damage, int *cost, int *reach) {
    if (strcmp(name, "PISTOL") == 0) {
        *damage = 7;
        *cost = 1;
        *reach = 4;
        return 1;
    }
    if (strcmp(name, "RIFLE") == 0) {
        *damage = 16;
        *cost = 2;
        *reach = 9;
        return 1;
    }
    if (strcmp(name, "CANNON") == 0) {
        *damage = 34;
        *cost = 4;
        *reach = 14;
        return 1;
    }
    return 0;
}

void guard_init(const GameState *state) {
    if (!state->initialized) {
        set_error("NO_INIT");
    }
}

void guard_alive(const GameState *state) {
    guard_init(state);
    if (state->initialized && !state->alive) {
        set_error("DEAD");
    }
}

int cmd_init(GameState *state, char *args[], int argc) {
    int radius = 0;
    int interval = 0;
    int amount = 0;
    int player_hp = 0;
    if (argc != 4) {
        set_error("ARGS");
        return 0;
    }
    if (!parse_int(args[0], 1, 100000, "ARGS", &radius)) {
        return 0;
    }
    if (!parse_int(args[1], 1, 1000, "ARGS", &interval)) {
        return 0;
    }
    if (!parse_int(args[2], 1, 1000, "ARGS", &amount)) {
        return 0;
    }
    if (!parse_int(args[3], 1, 100000, "ARGS", &player_hp)) {
        return 0;
    }
    state_reset(state, radius, interval, amount, player_hp);
    printf("OK INIT radius=%d\n", radius);
    return 1;
}

int cmd_spawn(GameState *state, char *args[], int argc) {
    char eid[ID_LIMIT + 1];
    char kind[8];
    int hp = 0;
    int bounty = 0;
    int dist = 0;
    int speed = 0;
    guard_alive(state);
    if (!state->initialized || !state->alive) {
        return 0;
    }
    if (argc != 6) {
        set_error("ARGS");
        return 0;
    }
    if (!parse_id(args[0], eid)) {
        return 0;
    }
    if (!parse_kind(args[1], kind)) {
        return 0;
    }
    if (!parse_int(args[2], 1, 10000, "ARGS", &hp)) {
        return 0;
    }
    if (!parse_int(args[3], 0, 100000, "ARGS", &bounty)) {
        return 0;
    }
    if (!parse_int(args[4], 1, 100000, "ARGS", &dist)) {
        return 0;
    }
    if (!parse_int(args[5], 1, 10, "ARGS", &speed)) {
        return 0;
    }
    if (state_find(state, eid) != NULL) {
        set_error("DUP_ID");
        return 0;
    }
    if (state->count >= MAX_ENEMIES) {
        set_error("CAP");
        return 0;
    }
    if (dist > state->arena) {
        set_error("RANGE");
        return 0;
    }
    Enemy unit;
    strcpy(unit.eid, eid);
    strcpy(unit.kind, kind);
    unit.hp = hp;
    unit.bounty = bounty;
    unit.dist = dist;
    unit.speed = speed;
    state_add(state, &unit);
    printf("OK SPAWN %s\n", eid);
    return 1;
}

int cmd_attack(GameState *state, char *args[], int argc) {
    char eid[ID_LIMIT + 1];
    int damage = 0;
    int cost = 0;
    int reach = 0;
    guard_alive(state);
    if (!state->initialized || !state->alive) {
        return 0;
    }
    if (argc != 2) {
        set_error("ARGS");
        return 0;
    }
    if (!parse_id(args[0], eid)) {
        return 0;
    }
    if (!lookup_weapon(args[1], &damage, &cost, &reach)) {
        set_error("WEAPON");
        return 0;
    }
    Enemy *target = state_find(state, eid);
    if (target == NULL) {
        set_error("NO_TARGET");
        return 0;
    }
    if (state->ammo < cost) {
        set_error("AMMO");
        return 0;
    }
    if (target->dist > reach) {
        set_error("OUT_OF_RANGE");
        return 0;
    }
    state->ammo -= cost;
    state->shots += 1;
    state->hits += 1;
    damage += state->combo * 2;
    target->hp -= damage;
    if (target->hp > 0) {
        state->combo = 0;
        printf("HIT %s hp=%d combo=%d\n", eid, target->hp, state->combo);
        return 1;
    }
    int bounty = target->bounty;
    int bonus = bounty * (10 + state->combo) / 10;
    state->score += bonus;
    state->kills += 1;
    state->combo += 1;
    if (state->combo > 10) {
        state->combo = 10;
    }
    if (state->combo > state->best_combo) {
        state->best_combo = state->combo;
    }
    state_drop(state, eid);
    printf("KILL %s score=%d combo=%d\n", eid, state->score, state->combo);
    return 1;
}

static int order_by_id(const void *left, const void *right) {
    const Enemy *a = (const Enemy *)left;
    const Enemy *b = (const Enemy *)right;
    return strcmp(a->eid, b->eid);
}

int cmd_tick(GameState *state, char *args[], int argc) {
    int n = 0;
    int swept = 0;
    guard_alive(state);
    if (!state->initialized || !state->alive) {
        return 0;
    }
    if (argc != 1) {
        set_error("ARGS");
        return 0;
    }
    if (!parse_int(args[0], 1, 1000, "TICK", &n)) {
        return 0;
    }
    int step = 0;
    while (step < n) {
        state->tick += 1;
        state->ammo = state->ammo + 3 < AMMO_CAP ? state->ammo + 3 : AMMO_CAP;
        int index = 0;
        while (index < state->count) {
            int moved = state->enemies[index].dist - state->enemies[index].speed;
            state->enemies[index].dist = moved > 0 ? moved : 0;
            index += 1;
        }
        Enemy ordered[MAX_ENEMIES];
        memcpy(ordered, state->enemies, sizeof(Enemy) * (size_t)state->count);
        qsort(ordered, (size_t)state->count, sizeof(Enemy), order_by_id);
        index = 0;
        while (index < state->count) {
            if (ordered[index].dist == 0) {
                state->hp -= bite_damage(ordered[index].kind);
            }
            index += 1;
        }
        if (state->hp <= 0) {
            state->hp = 0;
            state->alive = 0;
            printf("DIED tick=%d score=%d kills=%d\n", state->tick, state->score, state->kills);
            return 1;
        }
        if (state->tick % state->shrink_interval == 0) {
            state->arena -= state->shrink_amount;
            if (state->arena < 1) {
                state->arena = 1;
            }
            int kept = 0;
            index = 0;
            while (index < state->count) {
                if (state->enemies[index].dist > state->arena) {
                    swept += 1;
                } else {
                    state->enemies[kept] = state->enemies[index];
                    kept += 1;
                }
                index += 1;
            }
            state->count = kept;
        }
        step += 1;
    }
    printf("TICK tick=%d arena=%d hp=%d ammo=%d swept=%d score=%d\n", state->tick,
           state->arena, state->hp, state->ammo, swept, state->score);
    return 1;
}

int is_mutating(const char *verb) {
    return strcmp(verb, "SPAWN") == 0 || strcmp(verb, "ATTACK") == 0 || strcmp(verb, "TICK") == 0;
}
