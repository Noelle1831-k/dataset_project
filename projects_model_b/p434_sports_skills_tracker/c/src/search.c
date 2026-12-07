#include "common.h"

static int cmp_id(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    return strcmp(a->sid, b->sid);
}

static int cmp_mastery(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    int64_t am = met_mastery(a), bm = met_mastery(b);
    if (am != bm) return am > bm ? -1 : 1;
    return strcmp(a->sid, b->sid);
}

static int cmp_reps(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    if (a->reps != b->reps) return a->reps > b->reps ? -1 : 1;
    return strcmp(a->sid, b->sid);
}

static int cmp_board(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    int64_t am = met_mastery(a), bm = met_mastery(b);
    if (am != bm) return am > bm ? -1 : 1;
    if (a->best != b->best) return a->best > b->best ? -1 : 1;
    if (a->reps != b->reps) return a->reps > b->reps ? -1 : 1;
    return strcmp(a->sid, b->sid);
}

void srch_filter(const Registry *reg, const FilterSpec *spec, Skill **rows, size_t *count) {
    *rows = NULL;
    *count = 0;
    if (reg->count == 0) return;
    Skill *matches = (Skill *)malloc(reg->count * sizeof(Skill));
    if (matches == NULL) return;
    size_t used = 0;
    for (size_t i = 0; i < reg->count; i++) {
        const Skill *record = &reg->items[i];
        if (spec->has_sport && strcmp(record->sport, spec->sport) != 0) continue;
        if (spec->has_level && record->level != spec->level) continue;
        if (spec->has_min && met_mastery(record) < spec->minimum) continue;
        matches[used++] = *record;
    }
    if (used == 0) {
        free(matches);
        return;
    }
    if (strcmp(spec->order, "id") == 0) {
        qsort(matches, used, sizeof(Skill), cmp_id);
    } else if (strcmp(spec->order, "reps") == 0) {
        qsort(matches, used, sizeof(Skill), cmp_reps);
    } else {
        qsort(matches, used, sizeof(Skill), cmp_mastery);
    }
    *rows = matches;
    *count = used;
}

void srch_leaderboard(const Registry *reg, int64_t limit, Skill **rows, size_t *count) {
    *rows = NULL;
    *count = 0;
    if (reg->count == 0) return;
    Skill *ordered = (Skill *)malloc(reg->count * sizeof(Skill));
    if (ordered == NULL) return;
    memcpy(ordered, reg->items, reg->count * sizeof(Skill));
    qsort(ordered, reg->count, sizeof(Skill), cmp_board);
    size_t wanted = (size_t)limit;
    if (ordered == NULL) return;
    if (wanted < reg->count) ordered = (Skill *)realloc(ordered, wanted * sizeof(Skill));
    if (ordered == NULL) return;
    *rows = ordered;
    *count = wanted < reg->count ? wanted : reg->count;
}
