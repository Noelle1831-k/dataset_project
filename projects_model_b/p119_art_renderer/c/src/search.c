#include "common.h"

static int srch_compare(const void *left, const void *right) {
    const Layer *a = *(const Layer *const *)left;
    const Layer *b = *(const Layer *const *)right;
    int64_t scoreA = met_score(a);
    int64_t scoreB = met_score(b);
    if (scoreA != scoreB) {
        return scoreA > scoreB ? -1 : 1;
    }
    if (a->strokes != b->strokes) {
        return a->strokes > b->strokes ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_rank(Registry *registry, int64_t limit) {
    const Layer *rows[MAX_LAYERS];
    int count = 0;
    int index = 0;
    while (index < registry->count) {
        Layer *layer = &registry->items[index];
        if (dom_is_live(layer)) {
            rows[count] = layer;
            count += 1;
        }
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(rows[0]), srch_compare);
    int keep = count;
    if (limit < (int64_t)count) {
        keep = (int)limit;
    }
    int64_t values[MAX_LAYERS];
    index = 0;
    while (index < keep) {
        values[index] = met_score(rows[index]);
        met_print_rank_line(index + 1, rows[index], values[index]);
        index += 1;
    }
    int64_t mean = 0;
    int64_t median = 0;
    met_aggregate(values, keep, &mean, &median);
    met_print_rank_footer(keep, mean, median);
}
