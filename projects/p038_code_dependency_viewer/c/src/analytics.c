#include "app.h"

void ana_stats(const Store *st) {
    long long m = (long long)store_count(st);
    long long e = (long long)st->edge_count;
    long long mods = 0;
    long long classes = 0;
    long long total = 0;
    long long mx = 0;
    long long isolated = 0;
    size_t i = 0;
    while (i < st->count) {
        const Module *v = &st->mods[i];
        int ind = 0;
        int outd = 0;
        if (strcmp(v->kind, "MOD") == 0) {
            mods += 1;
        } else {
            classes += 1;
        }
        total += v->lines;
        if (v->lines > mx) {
            mx = v->lines;
        }
        q_degrees(st, (int)i, &ind, &outd);
        if (ind == 0 && outd == 0) {
            isolated += 1;
        }
        i += 1;
    }
    long long mean = 0;
    if (m > 0) {
        mean = total / m;
    }
    printf("STATS modules=%lld edges=%lld mod=%lld class=%lld lines=%lld mean=%lld max=%lld isolated=%lld\n",
           m, e, mods, classes, total, mean, mx, isolated);
}

void ana_impact(const Store *st, const char *mid) {
    int idx = store_find(st, mid);
    size_t cap = st->count;
    int *out = NULL;
    size_t count = 0;
    if (cap > 0) {
        out = (int *)malloc(cap * sizeof(int));
        if (out == NULL) {
            printf("IMPACT 0\n");
            return;
        }
        if (idx >= 0) {
            count = q_impact(st, idx, out, cap);
        }
    }
    printf("IMPACT %zu", count);
    size_t i = 0;
    while (i < count) {
        printf(" %s", st->mods[out[i]].id);
        i += 1;
    }
    printf("\n");
    free(out);
}

static bool ana_kind_match(const Module *m, const char *kind) {
    if (strcmp(kind, "ALL") == 0) {
        return true;
    }
    return strcmp(m->kind, kind) == 0;
}

void ana_list(const Store *st, const char *kind) {
    size_t total = 0;
    size_t i = 0;
    while (i < st->count) {
        if (ana_kind_match(&st->mods[i], kind)) {
            total += 1;
        }
        i += 1;
    }
    printf("LIST %zu\n", total);
    i = 0;
    while (i < st->count) {
        const Module *m = &st->mods[i];
        if (ana_kind_match(m, kind)) {
            int ind = 0;
            int outd = 0;
            q_degrees(st, (int)i, &ind, &outd);
            printf("%s %s %s %lld %d %d\n", m->id, m->name, m->kind, m->lines, ind, outd);
        }
        i += 1;
    }
}
