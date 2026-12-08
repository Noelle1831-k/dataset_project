#include "common.h"

int srch_scan(const GameState *state, FitRecord *records) {
    int i;
    for (i = 0; i < state->registry.count; ++i) {
        const Piece *piece = &state->registry.items[i];
        int cls = dom_fit(piece, &state->puzzle);
        int points = 0;
        if (cls == CLASS_EXACT) points = EXACT_POINTS;
        else if (cls == CLASS_PARTIAL) points = PARTIAL_POINTS;
        records[i].piece = *piece;
        records[i].points = points;
        records[i].cls = cls;
    }
    return state->registry.count;
}

int srch_filter(const FitRecord *input, int count, const int *shape, const int *cls,
                FitRecord *output) {
    int i;
    int used = 0;
    for (i = 0; i < count; ++i) {
        if (shape != NULL && input[i].piece.shape != *shape) continue;
        if (cls != NULL && input[i].cls != *cls) continue;
        output[used] = input[i];
        ++used;
    }
    return used;
}

static int cmp_id(const void *left, const void *right) {
    const FitRecord *a = (const FitRecord *)left;
    const FitRecord *b = (const FitRecord *)right;
    return strcmp(a->piece.id, b->piece.id);
}

static int cmp_fit(const void *left, const void *right) {
    const FitRecord *a = (const FitRecord *)left;
    const FitRecord *b = (const FitRecord *)right;
    if (a->points != b->points) return (a->points < b->points) ? 1 : -1;
    return strcmp(a->piece.id, b->piece.id);
}

static int cmp_x(const void *left, const void *right) {
    const FitRecord *a = (const FitRecord *)left;
    const FitRecord *b = (const FitRecord *)right;
    if (a->piece.x != b->piece.x) return (a->piece.x < b->piece.x) ? -1 : 1;
    if (a->piece.y != b->piece.y) return (a->piece.y < b->piece.y) ? -1 : 1;
    return strcmp(a->piece.id, b->piece.id);
}

static int cmp_y(const void *left, const void *right) {
    const FitRecord *a = (const FitRecord *)left;
    const FitRecord *b = (const FitRecord *)right;
    if (a->piece.y != b->piece.y) return (a->piece.y < b->piece.y) ? -1 : 1;
    if (a->piece.x != b->piece.x) return (a->piece.x < b->piece.x) ? -1 : 1;
    return strcmp(a->piece.id, b->piece.id);
}

void srch_sort(FitRecord *records, int count, int mode) {
    int (*compare)(const void *, const void *) = cmp_id;
    if (mode == 1) compare = cmp_fit;
    else if (mode == 2) compare = cmp_x;
    else if (mode == 3) compare = cmp_y;
    qsort(records, (size_t)count, sizeof(FitRecord), compare);
}

int srch_top_k(FitRecord *records, int count, int limit) {
    (void)records;
    if (limit < 0 || limit >= count) return count;
    return limit;
}

StatusCode srch_status_code(const char *raw, int *cls) {
    char name[16];
    size_t i = 0;
    while (raw[i] != '\0' && i + 1 < sizeof(name)) {
        name[i] = (char)tolower((unsigned char)raw[i]);
        ++i;
    }
    name[i] = '\0';
    if (strcmp(name, "exact") == 0) *cls = CLASS_EXACT;
    else if (strcmp(name, "partial") == 0) *cls = CLASS_PARTIAL;
    else if (strcmp(name, "mismatch") == 0) *cls = CLASS_MISMATCH;
    else if (strcmp(name, "off") == 0) *cls = CLASS_OFF;
    else return ST_STATUS;
    return ST_OK;
}

StatusCode srch_sort_mode(const char *raw, int *mode) {
    char name[16];
    size_t i = 0;
    while (raw[i] != '\0' && i + 1 < sizeof(name)) {
        name[i] = (char)tolower((unsigned char)raw[i]);
        ++i;
    }
    name[i] = '\0';
    if (strcmp(name, "id") == 0) *mode = 0;
    else if (strcmp(name, "fit") == 0) *mode = 1;
    else if (strcmp(name, "x") == 0) *mode = 2;
    else if (strcmp(name, "y") == 0) *mode = 3;
    else return ST_SORT;
    return ST_OK;
}
