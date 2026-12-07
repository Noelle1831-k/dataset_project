#include "common.h"

static int compare_total(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t nearest_rank(const int64_t *values, int count, int percent)
{
    int64_t rank = ((int64_t)percent * count + 99) / 100;
    int index = (int)(rank - 1);
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

ReportStats met_calculate(const Registry *reg)
{
    int64_t totals[MAX_PROJECTS];
    ReportStats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = reg->count;
    for (int index = 0; index < reg->count; ++index) {
        totals[index] = dom_estimate(&reg->items[index]).total;
    }
    if (stats.count == 0) {
        return stats;
    }
    qsort(totals, (size_t)stats.count, sizeof(int64_t), compare_total);
    for (int index = 0; index < reg->count; ++index) {
        stats.total += totals[index];
    }
    stats.mean = stats.total / stats.count;
    stats.median = totals[(stats.count - 1) / 2];
    stats.p90 = nearest_rank(totals, (int)stats.count, 90);
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(dom_status_for(totals[index]), "SLOW") == 0) {
            stats.slow += 1;
        }
    }
    return stats;
}

StatusCode met_report(const Registry *reg)
{
    ReportStats stats = met_calculate(reg);
    printf("OK REPORT count=%" PRId64 " total=%" PRId64
           " mean=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " slow=%" PRId64 "\n",
           stats.count, stats.total, stats.mean,
           stats.median, stats.p90, stats.slow);
    return ST_OK;
}
