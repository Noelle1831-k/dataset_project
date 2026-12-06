#include "app.h"

static int cmp_rank(const void *a, const void *b) {
    const Experiment *ea = *(const Experiment *const *)a;
    const Experiment *eb = *(const Experiment *const *)b;
    if (ea->yield_sum != eb->yield_sum) {
        return (ea->yield_sum > eb->yield_sum) ? -1 : 1;
    }
    if (ea->trial_count != eb->trial_count) {
        return (ea->trial_count > eb->trial_count) ? -1 : 1;
    }
    if (ea->eid < eb->eid) {
        return -1;
    }
    if (ea->eid > eb->eid) {
        return 1;
    }
    return 0;
}

void cmd_top_exp(Store *st, char **parts, int nparts) {
    if (nparts != 2) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long k = 0;
    if (!parse_positive(parts[1], &k)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Experiment *eligible[MAX_EXP];
    int n = 0;
    int i = 0;
    while (i < st->exp_n) {
        Experiment *e = &st->exps[i];
        if (e->alive && e->trial_count > 0) {
            eligible[n] = e;
            n += 1;
        }
        i++;
    }
    qsort(eligible, (size_t)n, sizeof(Experiment *), cmp_rank);
    long long limit = k;
    if (limit > (long long)n) {
        limit = (long long)n;
    }
    long long pos = 1;
    while (pos <= limit) {
        Experiment *e = eligible[pos - 1];
        printf("RANK %lld %d %lld %d\n", pos, e->eid, e->yield_sum, e->trial_count);
        pos++;
    }
    printf("END %lld\n", limit);
}
