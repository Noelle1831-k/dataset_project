#include "app.h"

static int cmp_score(const void *a, const void *b) {
    long long sa = *(const long long *)a;
    long long sb = *(const long long *)b;
    if (sa < sb) {
        return -1;
    }
    if (sa > sb) {
        return 1;
    }
    return 0;
}

static long long median_lower(long long *scores, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(scores, (size_t)n, sizeof(long long), cmp_score);
    int idx = (n - 1) / 2;
    return scores[idx];
}

void cmd_stats(Store *st, char **parts, int nparts) {
    (void)parts;
    if (nparts != 1) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long experiment_count = 0;
    long long trial_count = 0;
    long long yield_sum = 0;
    long long spent = 0;
    long long budget = 0;
    char *names[MAX_EXP];
    long long sums[MAX_EXP];
    int nf = 0;
    int i = 0;
    while (i < st->exp_n) {
        Experiment *e = &st->exps[i];
        if (e->alive) {
            experiment_count += 1;
            yield_sum += e->yield_sum;
            spent += e->spent;
            budget += e->budget;
            int j = 0;
            int found = -1;
            while (j < nf) {
                if (strcmp(names[j], e->field) == 0) {
                    found = j;
                    break;
                }
                j++;
            }
            if (found >= 0) {
                sums[found] += e->yield_sum;
            } else {
                names[nf] = e->field;
                sums[nf] = e->yield_sum;
                nf += 1;
            }
        }
        i++;
    }
    long long scores[MAX_TRIALS];
    long long low = 0;
    long long high = 0;
    i = 0;
    while (i < st->trial_n) {
        Trial *t = &st->trials[i];
        if (t->alive) {
            trial_count += 1;
            scores[trial_count - 1] = t->score;
            if (t->score < LOW_CUT) {
                low += 1;
            } else if (t->score > HIGH_CUT) {
                high += 1;
            }
        }
        i++;
    }
    long long avg = 0;
    if (trial_count > 0) {
        avg = yield_sum / trial_count;
    }
    long long med = median_lower(scores, (int)trial_count);
    printf("STATS TOTAL %lld %lld %lld %lld %lld\n", experiment_count, trial_count,
           yield_sum, spent, budget);
    printf("STATS AVG %lld\n", avg);
    printf("STATS MEDIAN %lld\n", med);
    printf("STATS OUTLIERS %lld %lld\n", low, high);
    printf("STATS FIELDS %d\n", nf);
    int best = -1;
    i = 0;
    while (i < nf) {
        if (best < 0) {
            best = i;
        } else if (sums[i] > sums[best]) {
            best = i;
        } else if (sums[i] == sums[best] && strcmp(names[i], names[best]) < 0) {
            best = i;
        }
        i++;
    }
    if (best < 0) {
        printf("STATS TOPFIELD NONE 0\n");
    } else {
        printf("STATS TOPFIELD %s %lld\n", names[best], sums[best]);
    }
}
