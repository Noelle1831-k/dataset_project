#include "app.h"

void make_play(Play *play, const char *id, const char *name,
               long long points, long long risk, long long turn) {
    size_t i = 0;
    while (id[i] != '\0' && i + 1 < (size_t)TOKEN_SIZE) {
        play->id[i] = id[i];
        i += 1;
    }
    play->id[i] = '\0';
    i = 0;
    while (name[i] != '\0' && i + 1 < (size_t)TOKEN_SIZE) {
        play->name[i] = name[i];
        i += 1;
    }
    play->name[i] = '\0';
    play->points = points;
    play->risk = risk;
    play->turn = turn;
}

void store_reset(Store *st) {
    st->active = false;
    st->name[0] = '\0';
    st->target = 0;
    st->max_turns = 0;
    st->count = 0;
    st->turn_seq = 0;
}

bool store_init(Store *st, const char *name,
                long long target, long long max_turns) {
    size_t i = 0;
    if (st->active) {
        return false;
    }
    while (name[i] != '\0' && i + 1 < (size_t)TOKEN_SIZE) {
        st->name[i] = name[i];
        i += 1;
    }
    st->name[i] = '\0';
    st->active = true;
    st->target = target;
    st->max_turns = max_turns;
    st->count = 0;
    st->turn_seq = 0;
    return true;
}

int store_count(const Store *st) {
    return st->count;
}

int store_free_slots(const Store *st) {
    return MAX_PLAYS - st->count;
}

bool store_at_capacity(const Store *st) {
    return st->count >= MAX_PLAYS;
}

int store_index_of(const Store *st, const char *pid) {
    int idx = 0;
    while (idx < st->count) {
        if (strcmp(st->plays[idx].id, pid) == 0) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

bool store_has(const Store *st, const char *pid) {
    return store_index_of(st, pid) >= 0;
}

long long store_next_turn(Store *st) {
    st->turn_seq += 1;
    return st->turn_seq;
}

void store_insert(Store *st, const Play *play) {
    int pos = st->count;
    int idx = 0;
    while (idx < st->count) {
        if (st->plays[idx].turn > play->turn) {
            pos = idx;
            break;
        }
        idx += 1;
    }
    if (st->count < MAX_PLAYS) {
        for (int move = st->count; move > pos; move -= 1) {
            st->plays[move] = st->plays[move - 1];
        }
        st->plays[pos] = *play;
        st->count += 1;
    }
}

void store_remove_at(Store *st, int idx) {
    if (idx < 0 || idx >= st->count) {
        return;
    }
    for (int move = idx; move + 1 < st->count; move += 1) {
        st->plays[move] = st->plays[move + 1];
    }
    st->count -= 1;
}
