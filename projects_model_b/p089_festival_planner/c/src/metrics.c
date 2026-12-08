#include "common.h"

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *) left;
    int64_t b = *(const int64_t *) right;
    return (a > b) - (a < b);
}

static int64_t series_mean(const int64_t *values, int count)
{
    int i;
    int64_t total = 0;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int64_t series_median(int64_t *values, int count)
{
    int middle;
    if (count == 0) return 0;
    qsort(values, (size_t) count, sizeof(int64_t), compare_values);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t series_p90(int64_t *values, int count)
{
    int rank;
    if (count == 0) return 0;
    qsort(values, (size_t) count, sizeof(int64_t), compare_values);
    rank = (9 * count + 9) / 10;
    return values[rank - 1];
}

void met_print_summary(const Registry *reg)
{
    int64_t fees[MAX_ARTISTS];
    int64_t draws[MAX_ARTISTS];
    int64_t sorted_fees[MAX_ARTISTS];
    int64_t sorted_draws[MAX_ARTISTS];
    int count = 0;
    int i;
    int64_t draw_median;
    int outliers = 0;
    int64_t profit;
    for (i = 0; i < reg->count; ++i) {
        if (reg->artists[i].active) {
            fees[count] = reg->artists[i].fee;
            draws[count] = reg->artists[i].draw;
            sorted_fees[count] = fees[count];
            sorted_draws[count] = draws[count];
            count += 1;
        }
    }
    draw_median = series_median(sorted_draws, count);
    for (i = 0; i < count; ++i) {
        if (draws[i] > 2 * draw_median) {
            outliers += 1;
        }
    }
    profit = reg->total_revenue - reg->total_cost;
    printf("SUMMARY day=%" PRId64 " lineup=%d active=%d capacity=%" PRId64
           " budget=%" PRId64 " revenue=%" PRId64 " cost=%" PRId64
           " profit=%" PRId64 " attendance=%" PRId64 " satisfaction=%" PRId64
           " genres=%d\n",
           reg->day, reg->count, count, reg->capacity, reg->budget,
           reg->total_revenue, reg->total_cost, profit, reg->last_attendance,
           reg->last_satisfaction, reg_genre_count(reg));
    printf("STATS fee_mean=%" PRId64 " fee_median=%" PRId64
           " draw_mean=%" PRId64 " draw_median=%" PRId64
           " draw_p90=%" PRId64 " draw_outliers=%d\n",
           series_mean(fees, count), series_median(sorted_fees, count),
           series_mean(draws, count), draw_median,
           series_p90(sorted_draws, count), outliers);
}
