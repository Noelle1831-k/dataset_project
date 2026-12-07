#include "app.h"

static int by_amount(const void *pa, const void *pb) {
    long long a = *(const long long *)pa;
    long long b = *(const long long *)pb;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void report_lines(Store *s, Out *out) {
    long long income = 0;
    long long expense = 0;
    long long rows = 0;
    long long amounts[MAX_ITEMS];
    int amountCount = 0;
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        if (!s->items[i].used) {
            continue;
        }
        rows += 1;
        if (strcmp(s->items[i].kind, "inc") == 0) {
            income += s->items[i].amount;
        } else {
            expense += s->items[i].amount;
            amounts[amountCount] = s->items[i].amount;
            amountCount += 1;
        }
    }
    CatStat stats[MAX_ITEMS];
    int catCount = collect_spend(s, stats, MAX_ITEMS);
    long long avg = 0;
    if (amountCount > 0) {
        avg = expense / (long long)amountCount;
    }
    long long median = 0;
    if (amountCount > 0) {
        qsort(amounts, (size_t)amountCount, sizeof(long long), by_amount);
        median = amounts[(amountCount - 1) / 2];
    }
    long long maximum = 0;
    long long minimum = 0;
    if (amountCount > 0) {
        maximum = amounts[0];
        minimum = amounts[0];
        for (int i = 1; i < amountCount; i += 1) {
            if (amounts[i] > maximum) {
                maximum = amounts[i];
            }
            if (amounts[i] < minimum) {
                minimum = amounts[i];
            }
        }
    }
    int over = 0;
    for (int i = 0; i < catCount; i += 1) {
        long long cap = limit_of(s, stats[i].cat);
        if (cap > 0 && stats[i].spent > cap) {
            over += 1;
        }
    }
    out_add(out, "INC %lld", income);
    out_add(out, "EXP %lld", expense);
    out_add(out, "NET %lld", income - expense);
    out_add(out, "CNT %lld", rows);
    out_add(out, "AVG %lld", avg);
    out_add(out, "MED %lld", median);
    out_add(out, "MAX %lld", maximum);
    out_add(out, "MIN %lld", minimum);
    out_add(out, "CATS %d", catCount);
    out_add(out, "OVER %d", over);
}
