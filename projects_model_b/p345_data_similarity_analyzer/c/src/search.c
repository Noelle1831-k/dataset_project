#include "common.h"
StatusCode srch_compare(const Registry *reg, const char *left, const char *right,
                        const char *metric, i64 *score) {
    int left_index = reg_find(reg, left);
    int right_index = reg_find(reg, right);
    if (left_index < 0 || right_index < 0) {
        return ST_NOT_FOUND;
    }
    *score = met_similarity(&reg->items[left_index], &reg->items[right_index], metric);
    return ST_OK;
}
static int row_cmp(const void *left, const void *right) {
    const ScoreRow *a = (const ScoreRow *)left;
    const ScoreRow *b = (const ScoreRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}
int srch_ranked(const Registry *reg, const char *target, const char *metric,
                i64 low, i64 high, int limit, ScoreRow *rows, int capacity) {
    int indices[REG_MAX_ITEMS];
    int target_index = reg_find(reg, target);
    int count = 0;
    if (target_index < 0) {
        return -1;
    }
    int ordered = reg_sorted_indices(reg, indices, REG_MAX_ITEMS);
    for (int cursor = 0; cursor < ordered && count < capacity; cursor++) {
        int item_index = indices[cursor];
        if (item_index == target_index) {
            continue;
        }
        i64 value = met_similarity(&reg->items[target_index], &reg->items[item_index], metric);
        if (value >= low && value <= high) {
            strcpy(rows[count].name, reg->items[item_index].name);
            rows[count].score = value;
            count++;
        }
    }
    qsort(rows, (size_t)count, sizeof(ScoreRow), row_cmp);
    if (limit >= 0 && count > limit) {
        count = limit;
    }
    return count;
}
int srch_matrix(const Registry *reg, const char *metric, char ids[][TOKEN_MAX + 1],
                MatrixRow *rows, int capacity) {
    int indices[REG_MAX_ITEMS];
    int count = reg_sorted_indices(reg, indices, REG_MAX_ITEMS);
    if (count > capacity) {
        count = capacity;
    }
    for (int row_index = 0; row_index < count; row_index++) {
        int left_index = indices[row_index];
        strcpy(ids[row_index], reg->items[left_index].name);
        strcpy(rows[row_index].name, reg->items[left_index].name);
        for (int col_index = 0; col_index < count; col_index++) {
            int right_index = indices[col_index];
            rows[row_index].scores[col_index] =
                met_similarity(&reg->items[left_index], &reg->items[right_index], metric);
        }
    }
    return count;
}
