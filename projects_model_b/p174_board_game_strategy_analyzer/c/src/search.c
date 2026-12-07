#include "common.h"
static int cmp_rank(const void *left, const void *right) {
    const Strategy *a = (const Strategy *)left;
    const Strategy *b = (const Strategy *)right;
    if (a->rate != b->rate) return a->rate > b->rate ? -1 : 1;
    if (a->games != b->games) return a->games > b->games ? -1 : 1;
    return strcmp(a->id, b->id);
}
int srch_rank(const Strategy *items, int count, Strategy *out) {
    int i;
    for (i = 0; i < count; ++i) out[i] = items[i];
    qsort(out, (size_t)count, sizeof(Strategy), cmp_rank);
    return count;
}
int srch_filter(const Strategy *items, int count, const char *archetype, Strategy *out) {
    int i, used = 0;
    for (i = 0; i < count; ++i) {
        if (strcmp(archetype, "ALL") == 0 || strcmp(items[i].archetype, archetype) == 0) {
            out[used++] = items[i];
        }
    }
    qsort(out, (size_t)used, sizeof(Strategy), cmp_rank);
    return used;
}
int srch_top(const Strategy *items, int count, int64_t k, Strategy *out) {
    int used = srch_rank(items, count, out);
    if (k <= 0) return 0;
    if (k < used) return (int)k;
    return used;
}
void srch_row(const Strategy *item, char *out, size_t size) {
    snprintf(out, size, "%s rate=%" PRId64 " games=%" PRId64 " wins=%" PRId64,
             item->id, item->rate, item->games, item->wins);
}
