#include "app.h"

void store_reset(ArenaState *st) {
    int i;
    strcpy(st->mode, "-");
    st->tick = 0;
    st->budget = 0;
    st->flag = 0;
    st->red_caps = 0;
    st->blue_caps = 0;
    st->total_dmg = 0;
    st->count = 0;
    for (i = 0; i < CAPACITY; i += 1) {
        st->fighters[i].id = 0;
        strcpy(st->fighters[i].team, "-");
        st->fighters[i].maxhp = 0;
        st->fighters[i].hp = 0;
        st->fighters[i].atk = 0;
        st->fighters[i].armor = 0;
        st->fighters[i].speed = 0;
        st->fighters[i].zone = 0;
        st->fighters[i].score = 0;
        st->fighters[i].elims = 0;
        st->fighters[i].guards = 0;
    }
}

Fighter *store_find(ArenaState *st, int fid) {
    int i;
    for (i = 0; i < st->count; i += 1) {
        if (st->fighters[i].id == fid) {
            return &st->fighters[i];
        }
    }
    return NULL;
}

bool store_append(ArenaState *st, const Fighter *unit) {
    if (st->count >= CAPACITY) {
        return false;
    }
    st->fighters[st->count] = *unit;
    st->count += 1;
    return true;
}

int store_alive_count(const ArenaState *st, const char *team) {
    int i;
    int total = 0;
    for (i = 0; i < st->count; i += 1) {
        if (st->fighters[i].hp > 0 && strcmp(st->fighters[i].team, team) == 0) {
            total += 1;
        }
    }
    return total;
}

int store_team_score(const ArenaState *st, const char *team) {
    int i;
    int total = 0;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->fighters[i].team, team) == 0) {
            total += st->fighters[i].score;
        }
    }
    return total;
}

bool store_has_team(const ArenaState *st, const char *team) {
    int i;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->fighters[i].team, team) == 0) {
            return true;
        }
    }
    return false;
}

void history_push(History *hist, const ArenaState *st) {
    if (hist->depth >= UNDO_LIMIT) {
        memmove(&hist->states[0], &hist->states[1],
                sizeof(ArenaState) * (size_t)(UNDO_LIMIT - 1));
        hist->depth = UNDO_LIMIT - 1;
    }
    hist->states[hist->depth] = *st;
    hist->depth += 1;
}

bool history_pop(History *hist, ArenaState *out) {
    if (hist->depth <= 0) {
        return false;
    }
    hist->depth -= 1;
    *out = hist->states[hist->depth];
    return true;
}
