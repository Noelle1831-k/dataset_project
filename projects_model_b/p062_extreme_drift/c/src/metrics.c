#include "common.h"

static int64_t met_percentile90(const int64_t *values, int count)
{
    int64_t index = 0;
    if (count <= 0) {
        return 0;
    }
    index = ((int64_t)count * 90) / 100;
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

static int64_t met_median(const int64_t *values, int count)
{
    if (count <= 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

void out_reset(Output *out)
{
    out->count = 0;
}

void out_push(Output *out, const char *text)
{
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LINE_MAX, "%s", text);
    out->count++;
}

void met_render_stats(const Registry *reg, char *buffer, size_t capacity)
{
    int64_t totals[MAX_DRIVERS];
    int count = 0;
    int64_t runs = 0;
    int64_t total = 0;
    int64_t spins = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t outliers = 0;
    for (int index = 0; index < reg->count; index++) {
        const DriftDriver *driver = &reg->drivers[index];
        totals[count] = driver->total;
        count++;
        runs += driver->runs;
        total += driver->total;
        spins += driver->spins;
    }
    srch_sort_i64(totals, count);
    mean = count > 0 ? total / count : 0;
    median = met_median(totals, count);
    p90 = met_percentile90(totals, count);
    outliers = srch_count_below(reg, mean / 2);
    snprintf(buffer, capacity,
             "STATS drivers=%d runs=%" PRId64 " total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%" PRId64 " spins=%" PRId64,
             count, runs, total, mean, median, p90, outliers, spins);
}
