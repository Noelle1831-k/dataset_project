#include "app.h"

static void set_error(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

void recruit(GameState *state, History *history, int pid, int units,
             char *out, size_t cap) {
    if (state->n <= 0) {
        set_error(out, cap, "STATE");
        return;
    }
    if (!valid_id(state, pid)) {
        set_error(out, cap, "ID");
        return;
    }
    Province *province = get_province(state, pid);
    if (province->owner != 'P') {
        set_error(out, cap, "OWN");
        return;
    }
    if (units < 1) {
        set_error(out, cap, "ARG");
        return;
    }
    int capacity = 20 + 3 * province->value;
    if (province->garrison + units > capacity) {
        set_error(out, cap, "CAPACITY");
        return;
    }
    int gold_cost = units * 3;
    int manpower_cost = units * 2;
    if (state->gold < gold_cost) {
        set_error(out, cap, "GOLD");
        return;
    }
    if (state->manpower < manpower_cost) {
        set_error(out, cap, "MANPOWER");
        return;
    }
    record_history(history, state);
    province->garrison += units;
    state->gold -= gold_cost;
    state->manpower -= manpower_cost;
    state->turns += 1;
    snprintf(out, cap, "OK RECRUIT %d %d %d %d", pid, province->garrison,
             state->gold, state->manpower);
}

void attack(GameState *state, History *history, int source_id, int target_id,
            int units, char *out, size_t cap) {
    if (state->n <= 0) {
        set_error(out, cap, "STATE");
        return;
    }
    if (!valid_id(state, source_id) || !valid_id(state, target_id)) {
        set_error(out, cap, "ID");
        return;
    }
    if (source_id == target_id) {
        set_error(out, cap, "SELF");
        return;
    }
    Province *source = get_province(state, source_id);
    Province *target = get_province(state, target_id);
    if (source->owner != 'P') {
        set_error(out, cap, "OWN");
        return;
    }
    if (target->owner == 'P') {
        set_error(out, cap, "TARGET");
        return;
    }
    if (units < 1 || source->garrison - units < 1) {
        set_error(out, cap, "TROOPS");
        return;
    }
    record_history(history, state);
    int attack_power = units * ATK[source->terrain] + 5 * source->value;
    int defense_power = target->garrison * DEF[target->terrain] +
                        30 * target->fort;
    source->garrison -= units;
    state->turns += 1;
    if (attack_power > defense_power) {
        int survivors = units - defense_power / 150;
        if (survivors < 1) {
            survivors = 1;
        }
        target->owner = 'P';
        target->garrison = survivors;
        target->fort = 0;
        snprintf(out, cap, "ATTACK WIN %d %d %d", target_id, survivors,
                 source->garrison);
        return;
    }
    int losses = attack_power / 150;
    if (losses < 1) {
        losses = 1;
    }
    target->garrison -= losses;
    if (target->garrison < 1) {
        target->garrison = 1;
    }
    snprintf(out, cap, "ATTACK LOSS %d %d %d", target_id, target->garrison,
             source->garrison);
}

void fortify(GameState *state, History *history, int pid, int points,
             char *out, size_t cap) {
    if (state->n <= 0) {
        set_error(out, cap, "STATE");
        return;
    }
    if (!valid_id(state, pid)) {
        set_error(out, cap, "ID");
        return;
    }
    Province *province = get_province(state, pid);
    if (province->owner != 'P') {
        set_error(out, cap, "OWN");
        return;
    }
    if (points < 1) {
        set_error(out, cap, "ARG");
        return;
    }
    if (province->fort + points > 100) {
        set_error(out, cap, "LIMIT");
        return;
    }
    int cost = points * 5;
    if (state->gold < cost) {
        set_error(out, cap, "GOLD");
        return;
    }
    record_history(history, state);
    province->fort += points;
    state->gold -= cost;
    state->turns += 1;
    snprintf(out, cap, "OK FORTIFY %d %d %d", pid, province->fort, state->gold);
}
