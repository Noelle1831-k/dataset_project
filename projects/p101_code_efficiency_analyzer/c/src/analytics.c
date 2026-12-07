#include "app.h"

static int compare_values(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t floor_mean(int64_t total, int64_t count)
{
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int64_t lower_median(const int64_t *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    int index = (count - 1) / 2;
    return values[index];
}

void cmd_stats(Store *store, const Tokens *tokens)
{
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = store_count(store);
    if (count == 0) {
        printf("STATS count=0 ops_total=0 ops_mean=0 ops_median=0 space_total=0 "
               "score_mean=0 score_median=0 score_min=0 score_max=0 "
               "grade_a=0 grade_b=0 grade_c=0 grade_d=0 grade_e=0\n");
        return;
    }
    int64_t ops_total = 0;
    int64_t space_total = 0;
    int64_t score_total = 0;
    int64_t score_min = 10000;
    int64_t score_max = 0;
    int64_t grade_counts[5] = {0, 0, 0, 0, 0};
    int64_t *ops_values = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    int64_t *score_values = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ops_values == NULL || score_values == NULL) {
        free(ops_values);
        free(score_values);
        printf("ERR STATE\n");
        return;
    }
    for (int i = 0; i < count; i += 1) {
        const Record *record = &store->items[i];
        int64_t score = score_of(record);
        ops_total += record->ops;
        space_total += record->space;
        score_total += score;
        score_values[i] = score;
        ops_values[i] = record->ops;
        if (score < score_min) {
            score_min = score;
        }
        if (score > score_max) {
            score_max = score;
        }
        int slot = grade_of(record)[0] - 'A';
        grade_counts[slot] += 1;
    }
    qsort(ops_values, (size_t)count, sizeof(int64_t), compare_values);
    qsort(score_values, (size_t)count, sizeof(int64_t), compare_values);
    printf("STATS count=%d ops_total=%lld ops_mean=%lld ops_median=%lld "
           "space_total=%lld score_mean=%lld score_median=%lld score_min=%lld "
           "score_max=%lld grade_a=%lld grade_b=%lld grade_c=%lld grade_d=%lld "
           "grade_e=%lld\n",
           count, (long long)ops_total, (long long)floor_mean(ops_total, count),
           (long long)lower_median(ops_values, count), (long long)space_total,
           (long long)floor_mean(score_total, count),
           (long long)lower_median(score_values, count), (long long)score_min,
           (long long)score_max, (long long)grade_counts[0],
           (long long)grade_counts[1], (long long)grade_counts[2],
           (long long)grade_counts[3], (long long)grade_counts[4]);
    free(ops_values);
    free(score_values);
}
