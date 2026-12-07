#include "app.h"

int collect_spend(Store *s, CatStat *out, int cap) {
    int count = 0;
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        if (!s->items[i].used || strcmp(s->items[i].kind, "exp") != 0) {
            continue;
        }
        int slot = -1;
        for (int k = 0; k < count; k += 1) {
            if (strcmp(out[k].cat, s->items[i].cat) == 0) {
                slot = k;
                break;
            }
        }
        if (slot >= 0) {
            out[slot].spent += s->items[i].amount;
        } else if (count < cap) {
            snprintf(out[count].cat, CAT_MAX, "%s", s->items[i].cat);
            out[count].spent = s->items[i].amount;
            count += 1;
        }
    }
    return count;
}

static int by_spend(const void *pa, const void *pb) {
    const CatStat *a = (const CatStat *)pa;
    const CatStat *b = (const CatStat *)pb;
    if (a->spent != b->spent) {
        return a->spent > b->spent ? -1 : 1;
    }
    return strcmp(a->cat, b->cat);
}

static long long usage_bps(long long spent, long long limit) {
    if (limit <= 0) {
        return 0;
    }
    return (spent * 10000LL) / limit;
}

const char *run_rank(Store *s, char *toks[], int ntok, Out *out) {
    if (ntok != 2) {
        return "E_ARG";
    }
    long long k = 0;
    if (!parse_ll(toks[1], &k) || k < 1 || k > 100) {
        return "E_ARG";
    }
    CatStat stats[MAX_ITEMS];
    int count = collect_spend(s, stats, MAX_ITEMS);
    qsort(stats, (size_t)count, sizeof(CatStat), by_spend);
    long long total = 0;
    for (int i = 0; i < count; i += 1) {
        total += stats[i].spent;
    }
    int top = count;
    if (top > (int)k) {
        top = (int)k;
    }
    for (int i = 0; i < top; i += 1) {
        long long cap = limit_of(s, stats[i].cat);
        out_add(out, "%d %s %lld %lld %lld", i + 1, stats[i].cat, stats[i].spent, cap, usage_bps(stats[i].spent, cap));
    }
    out_add(out, "SUM %lld", total);
    return NULL;
}
