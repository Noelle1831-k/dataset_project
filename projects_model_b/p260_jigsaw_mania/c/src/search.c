#include "common.h"

static int matches(const Board *board, const FilterSpec *filter) {
    if (filter->has_difficulty && board->difficulty != filter->difficulty) {
        return 0;
    }
    if (filter->has_status && dom_is_complete(board) != filter->status) {
        return 0;
    }
    if (filter->has_min && board->pieces < filter->min_pieces) {
        return 0;
    }
    if (filter->has_max && board->pieces > filter->max_pieces) {
        return 0;
    }
    return 1;
}

int srch_filter(Registry *reg, const FilterSpec *filter, Board *out[], int cap) {
    Board *sorted[MAX_BOARDS];
    int total = reg_collect_sorted(reg, sorted, MAX_BOARDS);
    int count = 0;
    int i;
    for (i = 0; i < total && count < cap; i++) {
        if (matches(sorted[i], filter)) { out[count++] = sorted[i]; }
    }
    return count;
}

static int compare_rank(const void *left, const void *right) {
    const Board *a = *(const Board *const *)left;
    const Board *b = *(const Board *const *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->elapsed != b->elapsed) {
        return a->elapsed < b->elapsed ? -1 : 1;
    }
    if (a->moves != b->moves) {
        return a->moves < b->moves ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_leaderboard(Registry *reg, int64_t top, Board *out[], int cap) {
    Board *all[MAX_BOARDS];
    int total = reg_collect_sorted(reg, all, MAX_BOARDS);
    int count = 0;
    int i;
    for (i = 0; i < total; i++) {
        if (dom_is_complete(all[i])) { out[count++] = all[i]; }
    }
    qsort(out, (size_t)count, sizeof(Board *), compare_rank);
    if ((int64_t)count > top) { count = (int)top; }
    if (count > cap) { count = cap; }
    return count;
}
