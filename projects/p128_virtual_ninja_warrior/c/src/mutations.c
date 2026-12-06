#include "app.h"

void engage(GameState *state, int enemy_id, const char *weapon, LineBuf *out) {
    if (state->down == 1) {
        lb_push(out, "ERR DOWN");
        return;
    }
    int base = weapon_damage(weapon);
    if (base < 0) {
        lb_push(out, "ERR WEAPON");
        return;
    }
    Enemy *enemy = find_enemy(state, enemy_id);
    if (enemy == NULL || enemy->alive == 0) {
        lb_push(out, "ERR NO_TARGET");
        return;
    }
    int bonus = (state->stealth + state->level) / 8;
    int net = base + bonus - enemy->armor;
    if (net < 1) {
        net = 1;
    }
    char line[LINE_LEN];
    if (net >= enemy->hp) {
        enemy->hp = 0;
        enemy->alive = 0;
        state->defeated += 1;
        state->score += enemy->threat + 5 * state->level;
        state->energy -= 2;
        if (state->energy < 0) {
            state->energy = 0;
        }
        state->stealth += 2;
        if (state->stealth > 100) {
            state->stealth = 100;
        }
        state->tick += 1;
        if (state->energy == 0) {
            state->down = 1;
        }
        snprintf(line, sizeof(line), "OK ENGAGE KILL %d dmg=%d score=%d",
                 enemy->id, net, state->score);
        lb_push(out, line);
        return;
    }
    enemy->hp -= net;
    state->energy -= (enemy->armor + 1) * 2;
    if (state->energy < 0) {
        state->energy = 0;
    }
    state->stealth -= 3;
    if (state->stealth < 0) {
        state->stealth = 0;
    }
    state->tick += 1;
    if (state->energy == 0) {
        state->down = 1;
    }
    snprintf(line, sizeof(line), "OK ENGAGE HIT %d dmg=%d hp=%d", enemy->id, net, enemy->hp);
    lb_push(out, line);
}

void move_step(GameState *state, int steps, LineBuf *out) {
    if (state->down == 1) {
        lb_push(out, "ERR DOWN");
        return;
    }
    if (steps < 1 || steps > 99) {
        lb_push(out, "ERR RANGE");
        return;
    }
    int target = state->position + steps;
    if (target > rooms_for(state->level)) {
        lb_push(out, "ERR BOUNDS");
        return;
    }
    int cost = steps * 2 + (steps * state->level) / 5;
    if (state->energy < cost) {
        lb_push(out, "ERR ENERGY");
        return;
    }
    state->position = target;
    state->energy -= cost;
    state->stealth -= steps;
    if (state->stealth < 0) {
        state->stealth = 0;
    }
    state->score += steps * 2;
    int trap = 0;
    if (target % 7 == 0) {
        trap = state->level * 3;
        state->energy -= trap;
        if (state->energy < 0) {
            state->energy = 0;
        }
    }
    state->tick += 1;
    if (state->energy == 0) {
        state->down = 1;
    }
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "OK MOVE pos=%d energy=%d stealth=%d trap=%d",
             state->position, state->energy, state->stealth, trap);
    lb_push(out, line);
}
