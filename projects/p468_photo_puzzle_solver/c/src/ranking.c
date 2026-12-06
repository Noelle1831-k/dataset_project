#include "app.h"

static int ranking_compare(const void *left_value, const void *right_value) {
    Puzzle *left = *(Puzzle *const *)left_value;
    Puzzle *right = *(Puzzle *const *)right_value;
    int left_pct = analytics_completion_pct(left);
    int right_pct = analytics_completion_pct(right);
    if (left_pct != right_pct) {
        return left_pct > right_pct ? -1 : 1;
    }
    {
        int left_fixed = analytics_count_fixed(left);
        int right_fixed = analytics_count_fixed(right);
        if (left_fixed != right_fixed) {
            return left_fixed > right_fixed ? -1 : 1;
        }
    }
    return strcmp(left->id, right->id);
}

void ranking_sort(Puzzle *items[], int count) {
    if (count < 2) {
        return;
    }
    qsort(items, (size_t)count, sizeof(Puzzle *), ranking_compare);
}
