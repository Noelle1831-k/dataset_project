#include "common.h"

static int g_mode = SORT_FEE;

static int cmp_vendor(const void *left, const void *right) {
    const Vendor *a = *(Vendor *const *)left;
    const Vendor *b = *(Vendor *const *)right;
    int id = strcmp(a->id, b->id);
    if (g_mode == SORT_ID) return id;
    if (g_mode == SORT_RATING) {
        if (a->rating != b->rating) return a->rating > b->rating ? -1 : 1;
        if (a->fee != b->fee) return a->fee < b->fee ? -1 : 1;
        return id;
    }
    if (a->fee != b->fee) return a->fee < b->fee ? -1 : 1;
    if (a->rating != b->rating) return a->rating > b->rating ? -1 : 1;
    return id;
}

Vendor *srch_pick_best(Registry *reg, const Event *event, int cat) {
    Vendor *best = NULL;
    for (int i = 0; i < reg->nvendors; i++) {
        Vendor *v = &reg->vendors[i];
        if (v->cat != cat || v->fee > event->budget) continue;
        if (reg_is_booked(reg, event->id, v->id)) continue;
        if (best == NULL) { best = v; continue; }
        int s1 = dom_score(event, v), s2 = dom_score(event, best);
        if (s1 > s2 || (s1 == s2 && (v->rating > best->rating ||
            (v->rating == best->rating && (v->fee < best->fee ||
            (v->fee == best->fee && strcmp(v->id, best->id) < 0)))))) best = v;
    }
    return best;
}

int srch_filter(Registry *reg, int cat, bool has_fee, int64_t maxfee, bool has_rating, int minrating,
                bool has_cap, int mincap, int mode, Vendor *rows[], int maxrows) {
    int count = 0;
    for (int i = 0; i < reg->nvendors && count < maxrows; i++) {
        Vendor *v = &reg->vendors[i];
        if (v->cat != cat) continue;
        if (has_fee && v->fee > maxfee) continue;
        if (has_rating && v->rating < minrating) continue;
        if (has_cap && v->capacity < mincap) continue;
        rows[count++] = v;
    }
    g_mode = mode;
    qsort(rows, (size_t)count, sizeof(Vendor *), cmp_vendor);
    return count;
}
