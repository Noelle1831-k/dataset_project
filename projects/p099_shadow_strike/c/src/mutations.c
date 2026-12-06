#include "app.h"

void command_add(GameState *state, History *history, const char *id,
                 const char *zone, int difficulty, int value, char *out) {
    if (!valid_name(zone)) {
        set_error(out, "BAD_ID");
        return;
    }
    if (store_find(state, id) >= 0) {
        set_error(out, "DUP_ID");
        return;
    }
    if (state->target_count >= MAX_TARGETS) {
        set_error(out, "FULL");
        return;
    }
    history_push(history, state);
    store_add(state, id, zone, difficulty, value);
    state->turn += 1;
    snprintf(out, OUT_SIZE, "OK ADD %s", id);
}

void command_update(GameState *state, History *history, const char *id,
                    const char *field, const char *raw_value, char *out) {
    Target *target = store_get(state, id);
    if (target == NULL) {
        set_error(out, "NOT_FOUND");
        return;
    }
    char name[MAX_TOKEN];
    lower_copy(field, name, MAX_TOKEN);
    char new_zone[MAX_ZONE + 1];
    snprintf(new_zone, sizeof(new_zone), "%s", target->zone);
    int new_difficulty = target->difficulty;
    int new_value = target->value;
    if (strcmp(name, "zone") == 0) {
        if (!valid_name(raw_value)) {
            set_error(out, "BAD_ID");
            return;
        }
        snprintf(new_zone, sizeof(new_zone), "%s", raw_value);
    } else if (strcmp(name, "difficulty") == 0) {
        if (!bounded_token(raw_value, 1, 100, &new_difficulty, out)) {
            return;
        }
    } else if (strcmp(name, "value") == 0) {
        if (!bounded_token(raw_value, 0, 10000, &new_value, out)) {
            return;
        }
    } else {
        set_error(out, "BAD_FIELD");
        return;
    }
    history_push(history, state);
    snprintf(target->zone, sizeof(target->zone), "%s", new_zone);
    target->difficulty = new_difficulty;
    target->value = new_value;
    state->turn += 1;
    snprintf(out, OUT_SIZE, "OK UPDATE %s %s", id, name);
}

void command_remove(GameState *state, History *history, const char *id, char *out) {
    int index = store_find(state, id);
    if (index < 0) {
        set_error(out, "NOT_FOUND");
        return;
    }
    history_push(history, state);
    store_remove_at(state, index);
    state->turn += 1;
    snprintf(out, OUT_SIZE, "OK REMOVE %s", id);
}

void command_strike(GameState *state, History *history, const char *id,
                    int power, int stealth, char *out) {
    Target *target = store_get(state, id);
    if (target == NULL) {
        set_error(out, "NOT_FOUND");
        return;
    }
    if (target->status != 0) {
        set_error(out, "TARGET_DOWN");
        return;
    }
    history_push(history, state);
    int effort = power * 3 + stealth * 2 + (100 - target->difficulty);
    target->attempts += 1;
    state->turn += 1;
    if (effort >= 240) {
        int gained = target->value * 2 + stealth * 5;
        state->score += gained;
        state->alert = state->alert - stealth * 2;
        if (state->alert < 0) {
            state->alert = 0;
        }
        state->combo += 1;
        target->status = 1;
        snprintf(out, OUT_SIZE, "OK STRIKE %s HIT %d %d %d",
                 id, gained, state->score, state->alert);
        return;
    }
    int penalty = power / 2;
    state->score -= penalty;
    state->alert += target->difficulty / 2 + 10;
    if (state->alert > 1000) {
        state->alert = 1000;
    }
    state->combo = 0;
    snprintf(out, OUT_SIZE, "OK STRIKE %s MISS %d %d",
             id, state->score, state->alert);
}
