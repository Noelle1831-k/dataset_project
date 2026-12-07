#include "app.h"

static int cmp_int(const void *a, const void *b) {
    int va = *(const int *)a;
    int vb = *(const int *)b;
    if (va < vb) {
        return -1;
    }
    if (va > vb) {
        return 1;
    }
    return 0;
}

static long long lower_median(int *values, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), cmp_int);
    int idx = (n - 1) / 2;
    return values[idx];
}

void cmd_stats(Store *st, const Tokens *t) {
    if (t->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    Entry exps[MAX_ENTRIES];
    Entry incs[MAX_ENTRIES];
    int ne = store_expenses(st, exps, MAX_ENTRIES);
    int ni = store_incomes(st, incs, MAX_ENTRIES);

    long long income = 0;
    int i = 0;
    while (i < ni) {
        income += incs[i].amount;
        i += 1;
    }
    long long expense = 0;
    i = 0;
    while (i < ne) {
        expense += exps[i].amount;
        i += 1;
    }
    long long net = income - expense;
    long long balance = net > 0 ? net : 0;

    long long overCount = 0;
    long long goalSum = 0;
    long long covered = 0;
    i = 0;
    while (i < ne) {
        goalSum += exps[i].goal;
        if (exps[i].goal > 0) {
            if (exps[i].amount > exps[i].goal) {
                overCount += 1;
            }
            long long ratio = ((long long)exps[i].amount * 10000) / exps[i].goal;
            if (ratio >= 10000) {
                covered += exps[i].amount;
            }
        }
        i += 1;
    }

    long long avgExp = ne > 0 ? expense / ne : 0;
    long long avgInc = ni > 0 ? income / ni : 0;

    int expAmounts[MAX_ENTRIES];
    int incAmounts[MAX_ENTRIES];
    i = 0;
    while (i < ne) {
        expAmounts[i] = exps[i].amount;
        i += 1;
    }
    i = 0;
    while (i < ni) {
        incAmounts[i] = incs[i].amount;
        i += 1;
    }
    long long medExp = lower_median(expAmounts, ne);
    long long medInc = lower_median(incAmounts, ni);

    char cats[MAX_ENTRIES][MAX_NAME];
    long long totals[MAX_ENTRIES];
    int nc = 0;
    long long expTotal = 0;
    i = 0;
    while (i < ne) {
        expTotal += exps[i].amount;
        int found = -1;
        int j = 0;
        while (j < nc) {
            if (strcmp(cats[j], exps[i].cat) == 0) {
                found = j;
                break;
            }
            j += 1;
        }
        if (found < 0) {
            memcpy(cats[nc], exps[i].cat, sizeof(cats[nc]));
            totals[nc] = exps[i].amount;
            nc += 1;
        } else {
            totals[found] += exps[i].amount;
        }
        i += 1;
    }
    char bestCat[MAX_NAME];
    long long bestTotal = 0;
    long long share = 0;
    if (nc == 0) {
        memcpy(bestCat, "-", sizeof(bestCat));
    } else {
        int best = 0;
        i = 1;
        while (i < nc) {
            if (totals[i] > totals[best]) {
                best = i;
            } else if (totals[i] == totals[best] && strcmp(cats[i], cats[best]) < 0) {
                best = i;
            }
            i += 1;
        }
        memcpy(bestCat, cats[best], sizeof(bestCat));
        bestTotal = totals[best];
        if (expTotal > 0) {
            share = (bestTotal * 10000) / expTotal;
        }
    }
    printf("BAL %lld %lld %lld %lld\n", income, expense, net, balance);
    printf("GOALS %lld %lld %lld\n", overCount, goalSum, covered);
    printf("AVG %lld %lld\n", avgExp, avgInc);
    printf("MED %lld %lld\n", medExp, medInc);
    printf("TOP %s %lld %lld\n", bestCat, bestTotal, share);
}
