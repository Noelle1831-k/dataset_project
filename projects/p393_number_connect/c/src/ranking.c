#include "app.h"

int rank_center_distance(const Store *store, int r, int c) {
    int row_distance = 2 * r - (store->rows + 1);
    if (row_distance < 0) {
        row_distance = -row_distance;
    }
    int col_distance = 2 * c - (store->cols + 1);
    if (col_distance < 0) {
        col_distance = -col_distance;
    }
    return row_distance + col_distance;
}

static int compare_candidates(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->mobility != b->mobility) {
        return a->mobility > b->mobility ? -1 : 1;
    }
    if (a->distance != b->distance) {
        return a->distance < b->distance ? -1 : 1;
    }
    if (a->r != b->r) {
        return a->r < b->r ? -1 : 1;
    }
    if (a->c != b->c) {
        return a->c < b->c ? -1 : 1;
    }
    return 0;
}

int rank_candidates(const Store *store, int limit, Candidate *out, int max_count) {
    int count = query_collect_candidates(store, out, max_count);
    if (count == 0) {
        return 0;
    }
    int following = query_next_value(store) + 1;
    for (int index = 0; index < count; index += 1) {
        out[index].mobility = query_mobility(store, out[index].r, out[index].c, following);
        out[index].distance = rank_center_distance(store, out[index].r, out[index].c);
    }
    qsort(out, (size_t)count, sizeof(Candidate), compare_candidates);
    int take = limit < count ? limit : count;
    for (int index = 0; index < take; index += 1) {
        out[index].rank = index + 1;
    }
    return take;
}
