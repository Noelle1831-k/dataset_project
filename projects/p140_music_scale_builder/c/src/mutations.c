#include "app.h"

void mut_create(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 5) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    int root = cli_ranged(t, 2, 0, 11, &err);
    int lo = cli_ranged(t, 3, 0, 8, &err);
    int hi = cli_ranged(t, 4, 0, 8, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    if (lo > hi) {
        out_err("DOMAIN");
        return;
    }
    if (store_find(st, id) != NULL) {
        out_err("DUP_ID");
        return;
    }
    if (st->nscales >= MAX_SCALES) {
        out_err("FULL");
        return;
    }
    history_push(st, hist);
    Scale scale;
    memset(&scale, 0, sizeof(scale));
    strcpy(scale.id, id);
    scale.root = root;
    scale.lo = lo;
    scale.hi = hi;
    store_insert(st, &scale);
    printf("OK CREATED %s\n", id);
}

void mut_add(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 3) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    int semitone = cli_ranged(t, 2, 0, 11, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    Scale *scale = store_find(st, id);
    if (scale == NULL) {
        out_err("NOENT");
        return;
    }
    if (scale->ndeg >= MAX_DEGREES) {
        out_err("FULL");
        return;
    }
    for (int index = 0; index < scale->ndeg; index += 1) {
        if (scale->deg[index] == semitone) {
            out_err("DUP_DEGREE");
            return;
        }
    }
    history_push(st, hist);
    scale->deg[scale->ndeg] = semitone;
    scale->ndeg += 1;
    sort_degrees(scale);
    printf("OK ADDED %s %d\n", id, scale->ndeg);
}

void mut_set(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 4) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    int index = cli_int(t, 2, &err);
    int semitone = cli_ranged(t, 3, 0, 11, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    Scale *scale = store_find(st, id);
    if (scale == NULL) {
        out_err("NOENT");
        return;
    }
    if (index < 1 || index > scale->ndeg) {
        out_err("NOENT");
        return;
    }
    int present = 0;
    for (int slot = 0; slot < scale->ndeg; slot += 1) {
        if (scale->deg[slot] == semitone) {
            present = 1;
            break;
        }
    }
    if (present && scale->deg[index - 1] != semitone) {
        out_err("DUP_DEGREE");
        return;
    }
    history_push(st, hist);
    scale->deg[index - 1] = semitone;
    sort_degrees(scale);
    printf("OK SET %s %d\n", id, scale->ndeg);
}

void mut_delete(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 3) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    int index = cli_int(t, 2, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    Scale *scale = store_find(st, id);
    if (scale == NULL) {
        out_err("NOENT");
        return;
    }
    if (index < 1 || index > scale->ndeg) {
        out_err("NOENT");
        return;
    }
    history_push(st, hist);
    for (int slot = index - 1; slot + 1 < scale->ndeg; slot += 1) {
        scale->deg[slot] = scale->deg[slot + 1];
    }
    scale->ndeg -= 1;
    printf("OK DELETED %s %d\n", id, scale->ndeg);
}

void mut_range(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 4) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    const char *id = cli_id(t, 1, &err);
    int lo = cli_ranged(t, 2, 0, 8, &err);
    int hi = cli_ranged(t, 3, 0, 8, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    if (lo > hi) {
        out_err("DOMAIN");
        return;
    }
    Scale *scale = store_find(st, id);
    if (scale == NULL) {
        out_err("NOENT");
        return;
    }
    history_push(st, hist);
    scale->lo = lo;
    scale->hi = hi;
    printf("OK RANGE %s %d %d\n", id, lo, hi);
}
