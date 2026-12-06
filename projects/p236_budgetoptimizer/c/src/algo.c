#include "algo.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fmt2(char *buf, size_t len, double value) {
    if (fabs(value) < 1e-9) {
        value = 0.0;
    }
    if (value < 0) {
        snprintf(buf, len, "-%.2f", -value);
        return;
    }
    snprintf(buf, len, "%.2f", value);
}

void pct_text(char *buf, size_t len, long long part, long long whole) {
    if (whole == 0) {
        fmt2(buf, len, 0.0);
        return;
    }
    long long scale = whole > 0 ? whole : -whole;
    long long mag = part > 0 ? part : -part;
    long long q = (mag * 10000) / scale;
    long long r = (mag * 10000) % scale;
    long long bump = (2 * r >= scale) ? 1 : 0;
    long long hundredths = q + bump;
    long long abs_q = hundredths < 0 ? -hundredths : hundredths;
    snprintf(buf, len, (hundredths < 0) ? "-%lld.%02lld" : "%lld.%02lld", abs_q / 100, abs_q % 100);
}

int cmp_value_desc(const void *a, const void *b) {
    const Entry *ea = (const Entry *)a;
    const Entry *eb = (const Entry *)b;
    if (ea->cents != eb->cents) {
        return ea->cents > eb->cents ? -1 : 1;
    }
    int c = strcmp(ea->cat, eb->cat);
    if (c != 0) {
        return c;
    }
    return strcmp(ea->id, eb->id);
}

void rank_expenses(const Entry *src, size_t n, Entry *dst, size_t *out_len) {
    size_t k = 0;
    for (size_t i = 0; i < n; i++) {
        if (strcmp(src[i].kind, "OUT") == 0) {
            dst[k] = src[i];
            k += 1;
        }
    }
    *out_len = k;
}

CutPlan greedy_cut(const Entry *entries, size_t n, long long target) {
    CutPlan plan;
    plan.chosen = NULL;
    plan.chosen_len = 0;
    plan.acc = 0;
    plan.possible = 0;
    size_t cap = n > 0 ? n : 1;
    Entry *pool = (Entry *)malloc(sizeof(Entry) * cap);
    Entry *pick = (Entry *)malloc(sizeof(Entry) * cap);
    if (pool == NULL || pick == NULL) {
        free(pool);
        free(pick);
        return plan;
    }
    size_t pool_len = 0;
    rank_expenses(entries, n, pool, &pool_len);
    qsort(pool, pool_len, sizeof(Entry), cmp_value_desc);
    long long acc = 0;
    size_t idx = 0;
    size_t pick_len = 0;
    while (idx < pool_len) {
        Entry cand = pool[idx];
        idx += 1;
        if (cand.cents <= 0) {
            continue;
        }
        pick[pick_len] = cand;
        pick_len += 1;
        acc += cand.cents;
        if (acc >= target) {
            break;
        }
    }
    if (acc >= target) {
        plan.possible = 1;
        plan.acc = acc;
        plan.chosen = pick;
        plan.chosen_len = pick_len;
        free(pool);
        return plan;
    }
    long long max_cut = 0;
    for (size_t i = 0; i < pool_len; i++) {
        max_cut += pool[i].cents;
    }
    plan.acc = max_cut;
    free(pick);
    free(pool);
    return plan;
}

int aggregate_categories(const Entry *entries, size_t n, CategoryTotal *out, size_t *out_len) {
    size_t used = 0;
    for (size_t i = 0; i < n; i++) {
        if (strcmp(entries[i].kind, "OUT") != 0) {
            continue;
        }
        size_t j = 0;
        int found = 0;
        while (j < used) {
            if (strcmp(out[j].cat, entries[i].cat) == 0) {
                out[j].spent += entries[i].cents;
                found = 1;
                break;
            }
            j += 1;
        }
        if (!found) {
            snprintf(out[used].cat, MAX_CAT + 1, "%s", entries[i].cat);
            out[used].spent = entries[i].cents;
            used += 1;
        }
    }
    *out_len = used;
    return (int)used;
}

static int cmp_spent_desc(const void *a, const void *b) {
    const CategoryTotal *ta = (const CategoryTotal *)a;
    const CategoryTotal *tb = (const CategoryTotal *)b;
    if (ta->spent != tb->spent) {
        return ta->spent > tb->spent ? -1 : 1;
    }
    return strcmp(ta->cat, tb->cat);
}

int top_categories(const CategoryTotal *totals, size_t n, size_t limit, CategoryTotal *out) {
    size_t used = 0;
    for (size_t i = 0; i < n; i++) {
        out[i] = totals[i];
        used += 1;
    }
    qsort(out, used, sizeof(CategoryTotal), cmp_spent_desc);
    if (used > limit) {
        used = limit;
    }
    return (int)used;
}

void balance_stats(const Entry *entries, size_t n, long long *mn, long long *mx, double *avg) {
    *mn = 0;
    *mx = 0;
    *avg = 0.0;
    if (n == 0) {
        return;
    }
    long long lo = entries[0].cents;
    long long hi = entries[0].cents;
    long long total = entries[0].cents;
    for (size_t i = 1; i < n; i++) {
        long long c = entries[i].cents;
        if (c < lo) {
            lo = c;
        }
        if (c > hi) {
            hi = c;
        }
        total += c;
    }
    *mn = lo;
    *mx = hi;
    *avg = (double)total / (double)n;
}

int binary_lookup(const char *const *ids, size_t n, const char *target) {
    int lo = 0;
    int hi = (int)n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = strcmp(ids[mid], target);
        if (c == 0) {
            return mid;
        } else if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}
