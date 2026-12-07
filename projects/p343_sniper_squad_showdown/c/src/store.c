#include "app.h"

void store_new_state(State *state) {
    memset(state, 0, sizeof(State));
    snprintf(state->mission, sizeof(state->mission), "%s", "");
    snprintf(state->status, sizeof(state->status), "%s", "IDLE");
    state->difficulty = 0;
    state->tick_limit = 0;
    state->tick = 0;
    state->alert = 0;
    state->sniper_count = 0;
    state->target_count = 0;
}

void store_make_sniper(Sniper *out, const char *sid, int skill, const char *rifle, int x, int y) {
    memset(out, 0, sizeof(Sniper));
    snprintf(out->id, sizeof(out->id), "%s", sid);
    snprintf(out->rifle, sizeof(out->rifle), "%s", rifle);
    snprintf(out->target, sizeof(out->target), "%s", "");
    snprintf(out->approach, sizeof(out->approach), "%s", "");
    snprintf(out->status, sizeof(out->status), "%s", "READY");
    out->skill = skill;
    out->x = x;
    out->y = y;
    out->ammo = 5 + skill / 20;
    out->kills = 0;
    out->misses = 0;
    out->score = 0;
    out->prep = 0;
    out->prep0 = 0;
    out->planned = false;
}

void store_make_target(Target *out, const char *tid, int x, int y, int value, int armor) {
    memset(out, 0, sizeof(Target));
    snprintf(out->id, sizeof(out->id), "%s", tid);
    snprintf(out->state, sizeof(out->state), "%s", "ACTIVE");
    out->x = x;
    out->y = y;
    out->value = value;
    out->armor = armor;
}

Sniper *store_find_sniper(State *state, const char *sid) {
    int i = 0;
    while (i < state->sniper_count) {
        if (strcmp(state->snipers[i].id, sid) == 0) {
            return &state->snipers[i];
        }
        i += 1;
    }
    return NULL;
}

Target *store_find_target(State *state, const char *tid) {
    int i = 0;
    while (i < state->target_count) {
        if (strcmp(state->targets[i].id, tid) == 0) {
            return &state->targets[i];
        }
        i += 1;
    }
    return NULL;
}

bool store_add_sniper(State *state, const Sniper *record) {
    if (state->sniper_count >= MAX_SNIPERS) {
        return false;
    }
    state->snipers[state->sniper_count] = *record;
    state->sniper_count += 1;
    return true;
}

bool store_add_target(State *state, const Target *record) {
    if (state->target_count >= MAX_TARGETS) {
        return false;
    }
    state->targets[state->target_count] = *record;
    state->target_count += 1;
    return true;
}

int store_count_targets(const State *state, const char *wanted) {
    int total = 0;
    int i = 0;
    while (i < state->target_count) {
        if (strcmp(state->targets[i].state, wanted) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int store_rifle_prep(const char *rifle) {
    if (strcmp(rifle, "AWM") == 0) {
        return 3;
    }
    if (strcmp(rifle, "SR25") == 0) {
        return 1;
    }
    return 2;
}

int store_rifle_acc(const char *rifle) {
    if (strcmp(rifle, "AWM") == 0) {
        return 18;
    }
    if (strcmp(rifle, "SR25") == 0) {
        return 4;
    }
    return 10;
}

void store_clone_state(State *dst, const State *src) {
    memcpy(dst, src, sizeof(State));
}
