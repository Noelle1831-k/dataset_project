#include "common.h"

static int srch_compare_motifs(const void *left, const void *right) {
    const Motif *a = (const Motif *)left;
    const Motif *b = (const Motif *)right;
    if (a->area != b->area) {
        return a->area > b->area ? -1 : 1;
    }
    if (a->ink != b->ink) {
        return a->ink > b->ink ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int srch_compare_placements(const void *left, const void *right) {
    const Placement *a = (const Placement *)left;
    const Placement *b = (const Placement *)right;
    int64_t area_a = dom_area_bps(a);
    int64_t area_b = dom_area_bps(b);
    if (area_a != area_b) {
        return area_a > area_b ? -1 : 1;
    }
    if (a->slot != b->slot) {
        return a->slot < b->slot ? -1 : 1;
    }
    return 0;
}

int srch_filter(Motif *motifs, int count, const char *kind, int low, int high) {
    int kept = 0;
    for (int index = 0; index < count; index++) {
        Motif current = motifs[index];
        bool kind_ok = strcmp(kind, "ANY") == 0 || strcmp(current.kind, kind) == 0;
        if (kind_ok && current.ink >= low && current.ink <= high) {
            motifs[kept] = current;
            kept++;
        }
    }
    qsort(motifs, (size_t)kept, sizeof(Motif), srch_compare_motifs);
    return kept;
}

void srch_top_placements(const Placement *placements, int count, int top_k,
                         Placement *out, int *out_count) {
    int limit = top_k < 0 ? 0 : top_k;
    if (limit > count) {
        limit = count;
    }
    for (int index = 0; index < count; index++) {
        out[index] = placements[index];
    }
    qsort(out, (size_t)count, sizeof(Placement), srch_compare_placements);
    *out_count = limit;
}
