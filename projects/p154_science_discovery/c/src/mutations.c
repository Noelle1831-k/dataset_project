#include "app.h"

void cmd_add_exp(Store *st, History *h, char **parts, int nparts) {
    if (nparts != 5) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long eid = 0;
    if (!parse_positive(parts[1], &eid) || eid > 2147483647LL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_field(parts[2])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long budget = 0;
    long long difficulty = 0;
    if (!parse_nonneg(parts[3], &budget) || !parse_positive(parts[4], &difficulty)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (budget > MAX_BUDGET || difficulty < 1 || difficulty > 10) {
        printf("ERR RANGE\n");
        return;
    }
    const char *err = store_add_exp(st, (int)eid, parts[2], budget, (int)difficulty);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    HistEntry he;
    he.kind = 0;
    he.eid = (int)eid;
    he.tid = 0;
    he.prev = 0;
    history_push(h, he);
    printf("OK EXP %lld\n", eid);
}

void cmd_add_trial(Store *st, History *h, char **parts, int nparts) {
    if (nparts != 5) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long eid = 0;
    long long tid = 0;
    if (!parse_positive(parts[1], &eid) || !parse_positive(parts[2], &tid)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (eid > 2147483647LL || tid > 2147483647LL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long cost = 0;
    long long score = 0;
    if (!parse_nonneg(parts[3], &cost) || !parse_nonneg(parts[4], &score)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (score > 10000) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_get_exp(st, (int)eid) == NULL) {
        printf("ERR NO_EXP\n");
        return;
    }
    const char *err = store_add_trial(st, (int)tid, (int)eid, cost, score);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    HistEntry he;
    he.kind = 1;
    he.eid = (int)eid;
    he.tid = (int)tid;
    he.prev = 0;
    history_push(h, he);
    Experiment *e = store_get_exp(st, (int)eid);
    printf("OK TRIAL %lld EXP %lld REMAIN %lld\n", tid, eid, e->budget - e->spent);
}

void cmd_set_state(Store *st, History *h, char **parts, int nparts) {
    if (nparts != 3) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long eid = 0;
    if (!parse_positive(parts[1], &eid) || eid > 2147483647LL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Experiment *e = store_get_exp(st, (int)eid);
    if (e == NULL) {
        printf("ERR NO_EXP\n");
        return;
    }
    int want = parse_state(parts[2]);
    if (want < 0) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (e->state == want) {
        printf("OK STATE %lld %s\n", eid, parts[2]);
        return;
    }
    if (e->state == 2) {
        printf("ERR STATE\n");
        return;
    }
    if (want == 2 && e->state == 0) {
        printf("ERR STATE\n");
        return;
    }
    int prev = e->state;
    e->state = want;
    HistEntry he;
    he.kind = 2;
    he.eid = (int)eid;
    he.tid = 0;
    he.prev = prev;
    history_push(h, he);
    printf("OK STATE %lld %s\n", eid, parts[2]);
}

void cmd_reset(Store *st, History *h) {
    store_reset(st);
    history_clear(h);
    printf("OK RESET\n");
}
