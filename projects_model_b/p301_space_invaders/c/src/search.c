#include "common.h"

static int points_compare(const void *left, const void *right) {
    const Alien *a = (const Alien *)left;
    const Alien *b = (const Alien *)right;
    if (a->points != b->points) return b->points - a->points;
    return (a->aid > b->aid) - (a->aid < b->aid);
}

void srch_filter(const Alien *rows, int count, const char *kind,
                 Alien *out, int *out_count) {
    int used = 0;
    for (int index = 0; index < count; index++) {
        if (kind == NULL) {
            out[used++] = rows[index];
            continue;
        }
        char name[16];
        dom_kind_name(rows[index].kind, name, sizeof(name));
        if (strcmp(name, kind) == 0) out[used++] = rows[index];
    }
    *out_count = used;
}

void srch_top(const Alien *rows, int count, int limit,
              Alien *out, int *out_count) {
    Alien ranked[MAX_ALIENS];
    for (int index = 0; index < count; index++) ranked[index] = rows[index];
    qsort(ranked, (size_t)count, sizeof(Alien), points_compare);
    int keep = count;
    if (keep > limit) keep = limit;
    for (int index = 0; index < keep; index++) out[index] = ranked[index];
    *out_count = keep;
}
