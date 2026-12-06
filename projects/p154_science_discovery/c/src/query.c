#include "app.h"

static int cmp_exp_eid(const void *a, const void *b) {
    const Experiment *ea = *(const Experiment *const *)a;
    const Experiment *eb = *(const Experiment *const *)b;
    if (ea->eid < eb->eid) {
        return -1;
    }
    if (ea->eid > eb->eid) {
        return 1;
    }
    return 0;
}

void cmd_list_exp(Store *st, char **parts, int nparts) {
    if (nparts > 2) {
        printf("ERR BAD_ARG\n");
        return;
    }
    const char *want = NULL;
    if (nparts == 2) {
        if (!valid_field(parts[1])) {
            printf("ERR BAD_ARG\n");
            return;
        }
        want = parts[1];
    }
    Experiment *rows[MAX_EXP];
    int nrows = 0;
    int i = 0;
    while (i < st->exp_n) {
        Experiment *e = &st->exps[i];
        if (e->alive) {
            if (want == NULL || strcmp(e->field, want) == 0) {
                rows[nrows] = e;
                nrows += 1;
            }
        }
        i++;
    }
    qsort(rows, (size_t)nrows, sizeof(Experiment *), cmp_exp_eid);
    for (i = 0; i < nrows; i++) {
        Experiment *e = rows[i];
        printf("EXP %d %s %lld %lld %d %s %d\n", e->eid, e->field, e->budget,
               e->spent, e->difficulty, STATE_NAMES[e->state], e->trial_count);
    }
    printf("END %d\n", nrows);
}
