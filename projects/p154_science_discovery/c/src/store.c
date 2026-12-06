#include "app.h"

const char *const STATE_NAMES[3] = {"OPEN", "LOCKED", "ARCHIVED"};

void store_init(Store *st) {
    store_reset(st);
}

void store_reset(Store *st) {
    st->exp_n = 0;
    st->trial_n = 0;
    st->exp_seq = 0;
}

Experiment *store_get_exp(Store *st, int eid) {
    int i = 0;
    while (i < st->exp_n) {
        Experiment *e = &st->exps[i];
        if (e->alive && e->eid == eid) {
            return e;
        }
        i++;
    }
    return NULL;
}

const char *store_add_exp(Store *st, int eid, const char *field,
                          long long budget, int difficulty) {
    if (store_get_exp(st, eid) != NULL) {
        return "DUP_ID";
    }
    if (st->exp_n >= MAX_EXP) {
        return "CAPACITY";
    }
    Experiment *e = &st->exps[st->exp_n];
    memset(e, 0, sizeof(Experiment));
    e->eid = eid;
    strncpy(e->field, field, FIELD_MAX);
    e->field[FIELD_MAX] = '\0';
    e->budget = budget;
    e->difficulty = difficulty;
    e->state = 0;
    e->alive = 1;
    st->exp_n += 1;
    st->exp_seq += 1;
    return NULL;
}

const char *store_add_trial(Store *st, int tid, int eid, long long cost, long long score) {
    int i = 0;
    while (i < st->trial_n) {
        if (st->trials[i].alive && st->trials[i].tid == tid) {
            return "DUP_ID";
        }
        i++;
    }
    if (st->trial_n >= MAX_TRIALS) {
        return "CAPACITY";
    }
    Experiment *e = store_get_exp(st, eid);
    if (e == NULL) {
        return "NO_EXP";
    }
    if (e->state != 0) {
        return "STATE";
    }
    if (e->spent + cost > e->budget) {
        return "OVER_BUDGET";
    }
    Trial *t = &st->trials[st->trial_n];
    memset(t, 0, sizeof(Trial));
    t->tid = tid;
    t->eid = eid;
    t->cost = cost;
    t->score = score;
    t->alive = 1;
    st->trial_n += 1;
    e->trial_count += 1;
    e->spent += cost;
    e->yield_sum += score;
    return NULL;
}

bool store_remove_exp(Store *st, int eid) {
    Experiment *e = store_get_exp(st, eid);
    if (e == NULL) {
        return false;
    }
    int i = 0;
    while (i < st->trial_n) {
        Trial *t = &st->trials[i];
        if (t->alive && t->eid == eid) {
            t->alive = 0;
        }
        i++;
    }
    e->alive = 0;
    return true;
}

bool store_remove_trial(Store *st, int tid) {
    int i = 0;
    while (i < st->trial_n) {
        Trial *t = &st->trials[i];
        if (t->alive && t->tid == tid) {
            Experiment *e = store_get_exp(st, t->eid);
            if (e != NULL) {
                e->trial_count -= 1;
                e->spent -= t->cost;
                e->yield_sum -= t->score;
            }
            t->alive = 0;
            return true;
        }
        i++;
    }
    return false;
}
