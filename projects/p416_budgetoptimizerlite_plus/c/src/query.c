#include "app.h"

static int matches(const Entity *ent, const char *kindFilter, long long lo, long long hi) {
    if (ent->amount < lo || ent->amount > hi) {
        return 0;
    }
    return strcmp(kindFilter, "all") == 0 || strcmp(ent->kind, kindFilter) == 0;
}

static int before_row(const void *pa, const void *pb) {
    const Entity *a = *(const Entity *const *)pa;
    const Entity *b = *(const Entity *const *)pb;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

const char *run_list(Store *s, char *toks[], int ntok, Out *out) {
    if (ntok != 4) {
        return "E_ARG";
    }
    const char *kindFilter = toks[1];
    if (strcmp(kindFilter, "inc") != 0 && strcmp(kindFilter, "exp") != 0 && strcmp(kindFilter, "all") != 0) {
        return "E_KIND";
    }
    long long lo = 0;
    if (!parse_bound(toks[2], &lo)) {
        return "E_ARG";
    }
    long long hi = 0;
    if (!parse_bound(toks[3], &hi)) {
        return "E_ARG";
    }
    if (lo > hi) {
        return "E_RANGE";
    }
    Entity *rows[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < MAX_ITEMS; i += 1) {
        if (!s->items[i].used) {
            continue;
        }
        if (matches(&s->items[i], kindFilter, lo, hi)) {
            rows[count] = &s->items[i];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Entity *), before_row);
    for (int i = 0; i < count; i += 1) {
        Entity *ent = rows[i];
        out_add(out, "%s %s %s %lld %d", ent->eid, ent->kind, ent->cat, ent->amount, ent->day);
    }
    out_add(out, "CNT %d", count);
    return NULL;
}
