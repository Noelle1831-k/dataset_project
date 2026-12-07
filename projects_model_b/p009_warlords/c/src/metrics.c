#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

void met_evaluate(const Registry *reg, Metrics *metrics) {
    Warlord active[WR_CAPACITY];
    int64_t values[WR_CAPACITY];
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        if (dom_is_active(&reg->items[index])) {
            active[count] = reg->items[index];
            count++;
        }
    }
    for (int index = 0; index < count; index++) {
        values[index] = dom_power(&active[index]);
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    metrics->total = count;
    metrics->mean = 0;
    metrics->median = 0;
    metrics->top = 0;
    if (count == 0) {
        return;
    }
    int64_t sum = 0;
    for (int index = 0; index < count; index++) {
        sum += values[index];
    }
    metrics->mean = sum / count;
    if (count % 2 == 1) {
        metrics->median = values[count / 2];
    } else {
        metrics->median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    metrics->top = values[count - 1];
}

void met_render_filter(const Warlord *rows, int count) {
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        printf("ROW id=%" PRId64 " name=%s terrain=%s power=%" PRId64
               " troops=%" PRId64 " gold=%" PRId64 "\n",
               rows[index].ident, rows[index].name,
               lex_terrain_name(rows[index].terrain), dom_power(&rows[index]),
               rows[index].troops, rows[index].gold);
    }
}

void met_render_leaderboard(const Registry *reg, const Warlord *rows,
                            int count) {
    Metrics stats;
    met_evaluate(reg, &stats);
    printf("OK LEADERBOARD count=%d\n", count);
    for (int index = 0; index < count; index++) {
        printf("RANK pos=%d id=%" PRId64 " name=%s power=%" PRId64
               " troops=%" PRId64 " gold=%" PRId64 "\n",
               index + 1, rows[index].ident, rows[index].name,
               dom_power(&rows[index]), rows[index].troops, rows[index].gold);
    }
    printf("SUMMARY total=%" PRId64 " mean_power=%" PRId64
           " median_power=%" PRId64 " top_power=%" PRId64 "\n",
           stats.total, stats.mean, stats.median, stats.top);
}
