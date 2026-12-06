#include "app.h"

static int blocked(State *state, char *out) {
    if (state->over) {
        fail_text(out, "GAME_OVER");
        return 1;
    }
    return 0;
}

void op_spawn(State *state, History *hist, const Tokens *args, char *out) {
    if (blocked(state, out)) {
        return;
    }
    if (args->count != 5) {
        fail_text(out, "ARGS");
        return;
    }
    char eid[20];
    if (!parse_id(args->items[0], eid)) {
        fail_text(out, "SYNTAX");
        return;
    }
    int x = 0;
    int y = 0;
    int hp = 0;
    int value = 0;
    int ok = bounded_uint(args->items[1], 0, state->width - 1, &x);
    ok = ok && bounded_uint(args->items[2], 0, state->height - 1, &y);
    ok = ok && bounded_uint(args->items[3], 1, 9999, &hp);
    ok = ok && bounded_uint(args->items[4], 0, 9999, &value);
    if (!ok) {
        fail_text(out, "DOMAIN");
        return;
    }
    if (find_enemy(state, eid) >= 0) {
        fail_text(out, "DUPLICATE");
        return;
    }
    if (state->enemy_count >= MAX_ENEMIES) {
        fail_text(out, "CAP");
        return;
    }
    history_record(hist, state);
    Enemy *enemy = &state->enemies[state->enemy_count];
    strcpy(enemy->id, eid);
    enemy->x = x;
    enemy->y = y;
    enemy->hp = hp;
    enemy->value = value;
    enemy->alive = 1;
    state->enemy_count += 1;
    sprintf(out, "OK SPAWN %s", eid);
}

void op_move(State *state, History *hist, const Tokens *args, char *out) {
    if (blocked(state, out)) {
        return;
    }
    if (args->count != 2) {
        fail_text(out, "ARGS");
        return;
    }
    int dx = 0;
    int dy = 0;
    if (!bounded(args->items[0], -10, 10, &dx) || !bounded(args->items[1], -10, 10, &dy)) {
        fail_text(out, "DOMAIN");
        return;
    }
    int cost = abs_int(dx) + abs_int(dy);
    if (cost > state->fuel) {
        fail_text(out, "FUEL");
        return;
    }
    history_record(hist, state);
    state->fuel -= cost;
    state->tick += 1;
    state->px = clamp_int(state->px + dx, 0, state->width - 1);
    state->py = clamp_int(state->py + dy, 0, state->height - 1);
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    int i = 0;
    while (i < alive_n) {
        Enemy *enemy = &state->enemies[alive_idx[i]];
        if (chebyshev(enemy->x, enemy->y, state->px, state->py) <= 1) {
            int damage = enemy->hp;
            if (damage < 2) {
                damage = 2;
            }
            state->hull -= damage;
            state->collisions += 1;
        }
        i += 1;
    }
    if (state->hull <= 0) {
        state->hull = 0;
        state->over = 1;
    }
    sprintf(out, "OK MOVE %d %d %d", state->px, state->py, state->hull);
}

void op_fire(State *state, History *hist, const Tokens *args, char *out) {
    if (blocked(state, out)) {
        return;
    }
    if (args->count != 1) {
        fail_text(out, "ARGS");
        return;
    }
    char eid[20];
    if (!parse_id(args->items[0], eid)) {
        fail_text(out, "SYNTAX");
        return;
    }
    int index = find_enemy(state, eid);
    if (index < 0 || !state->enemies[index].alive) {
        fail_text(out, "NO_TARGET");
        return;
    }
    Enemy *enemy = &state->enemies[index];
    int reach = 2 + state->level;
    if (chebyshev(enemy->x, enemy->y, state->px, state->py) > reach) {
        fail_text(out, "RANGE");
        return;
    }
    history_record(hist, state);
    enemy->alive = 0;
    state->kills += 1;
    state->score += enemy->value + 2 * enemy->hp;
    state->credits += enemy->value;
    state->tick += 1;
    if (state->kills % 5 == 0 && state->level < LEVEL_CAP) {
        state->level += 1;
    }
    sprintf(out, "OK FIRE %s %d", eid, state->score);
}

void op_upgrade(State *state, History *hist, const Tokens *args, char *out) {
    if (blocked(state, out)) {
        return;
    }
    if (args->count != 2) {
        fail_text(out, "ARGS");
        return;
    }
    char kind[TOKEN_LEN];
    strcpy(kind, args->items[0]);
    upper_text(kind);
    int cost = 0;
    if (strcmp(kind, "HULL") == 0) {
        cost = 30;
    } else if (strcmp(kind, "FUEL") == 0) {
        cost = 15;
    } else if (strcmp(kind, "BLASTER") == 0) {
        cost = 50;
    } else {
        fail_text(out, "DOMAIN");
        return;
    }
    int units = 0;
    if (!bounded_uint(args->items[1], 1, 10, &units)) {
        fail_text(out, "DOMAIN");
        return;
    }
    cost *= units;
    if (cost > state->credits) {
        fail_text(out, "CREDITS");
        return;
    }
    if (strcmp(kind, "HULL") == 0 && state->hull >= HULL_CAP) {
        fail_text(out, "CAP");
        return;
    }
    if (strcmp(kind, "FUEL") == 0 && state->fuel >= FUEL_CAP) {
        fail_text(out, "CAP");
        return;
    }
    if (strcmp(kind, "BLASTER") == 0 && state->level >= LEVEL_CAP) {
        fail_text(out, "CAP");
        return;
    }
    history_record(hist, state);
    state->credits -= cost;
    state->tick += 1;
    if (strcmp(kind, "HULL") == 0) {
        state->hull = clamp_int(state->hull + 10 * units, 0, HULL_CAP);
    } else if (strcmp(kind, "FUEL") == 0) {
        state->fuel = clamp_int(state->fuel + 20 * units, 0, FUEL_CAP);
    } else {
        state->level = clamp_int(state->level + units, 1, LEVEL_CAP);
    }
    sprintf(out, "OK UPGRADE %s %d", kind, state->level);
}
