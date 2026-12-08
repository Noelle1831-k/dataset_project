#include "common.h"

bool jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->capacity = 500;
    return true;
}

void jrn_free(Journal *journal) {
    int i;
    for (i = 0; i < journal->len; ++i) {
        vec_free(&journal->frames[i]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static bool jrn_reserve(Journal *journal, int needed) {
    TripVec *next;
    int cap;
    if (needed <= journal->cap) {
        return true;
    }
    cap = journal->cap == 0 ? 8 : journal->cap;
    while (cap < needed) {
        cap *= 2;
    }
    next = (TripVec *)realloc(journal->frames, sizeof(TripVec) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    journal->frames = next;
    journal->cap = cap;
    return true;
}

bool jrn_record(Journal *journal, const TripVec *state, Err *err) {
    TripVec copy;
    int i;
    vec_init(&copy);
    for (i = 0; i < state->len; ++i) {
        if (!vec_push(&copy, &state->items[i])) {
            vec_free(&copy);
            err_set(err, "ERR BAD_ARG");
            return false;
        }
    }
    if (journal->len >= journal->capacity) {
        vec_free(&journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                sizeof(TripVec) * (size_t)(journal->len - 1));
        journal->len -= 1;
    }
    if (!jrn_reserve(journal, journal->len + 1)) {
        vec_free(&copy);
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    journal->frames[journal->len] = copy;
    journal->len += 1;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->len;
}

bool jrn_rollback(Journal *journal, int64_t steps, TripVec *out, Err *err) {
    int target;
    int i;
    if (steps < 1 || steps > journal->len) {
        err_set(err, "ERR BAD_ROLLBACK");
        return false;
    }
    target = journal->len - (int)steps;
    vec_init(out);
    for (i = 0; i < journal->frames[target].len; ++i) {
        if (!vec_push(out, &journal->frames[target].items[i])) {
            vec_free(out);
            err_set(err, "ERR BAD_ARG");
            return false;
        }
    }
    for (i = target; i < journal->len; ++i) {
        vec_free(&journal->frames[i]);
    }
    journal->len = target;
    return true;
}
