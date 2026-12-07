#include "common.h"

static int compare_sales(const void *left, const void *right) {
    const Sale *a = (const Sale *)left;
    const Sale *b = (const Sale *)right;
    return strcmp(a->id, b->id);
}

size_t srch_filter(const Registry *reg, const char *region, const char *status,
                   int64_t low, int64_t high, Sale *out, size_t cap) {
    size_t index, count = 0;
    for (index = 0; index < reg->count && count < cap; index += 1) {
        const Sale *sale = &reg->records[index];
        if (strcmp(region, "ANY") != 0 && strcmp(sale->region, region) != 0) continue;
        if (strcmp(status, "ANY") != 0 && strcmp(dom_status(sale), status) != 0) continue;
        if (sale->amount < low || sale->amount > high) continue;
        out[count++] = *sale;
    }
    qsort(out, count, sizeof(Sale), compare_sales);
    return count;
}

static int compare_boards(const void *left, const void *right) {
    const BoardRow *a = (const BoardRow *)left;
    const BoardRow *b = (const BoardRow *)right;
    if (a->revenue != b->revenue) return a->revenue > b->revenue ? -1 : 1;
    return strcmp(a->rep, b->rep);
}

size_t srch_leaderboard(const Registry *reg, size_t limit, BoardRow *out, size_t cap) {
    size_t index, count = 0;
    for (index = 0; index < reg->count; index += 1) {
        const Sale *sale = &reg->records[index];
        size_t slot;
        if (!sale->closed) continue;
        for (slot = 0; slot < count; slot += 1)
            if (strcmp(out[slot].rep, sale->rep) == 0) break;
        if (slot == count) {
            if (count >= cap) break;
            memset(&out[count], 0, sizeof(out[count]));
            strcpy(out[count].rep, sale->rep);
            count += 1;
        }
        out[slot].revenue += sale->amount;
        out[slot].deals += 1;
    }
    qsort(out, count, sizeof(BoardRow), compare_boards);
    if (count > limit) count = limit;
    return count;
}
