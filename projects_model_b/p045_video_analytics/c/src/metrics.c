#include "common.h"

static int compare_values(const void *left, const void *right)
{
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

void met_rollup(const int64_t *values, int n, MetStats *stats)
{
    int64_t ordered[MAX_FEEDS];
    int64_t total = 0;
    int index;
    memset(stats, 0, sizeof(*stats));
    stats->samples = n;
    if (n <= 0) {
        return;
    }
    if (n > MAX_FEEDS) {
        n = MAX_FEEDS;
        stats->samples = n;
    }
    for (index = 0; index < n; index += 1) {
        ordered[index] = values[index];
        total += values[index];
    }
    qsort(ordered, (size_t)n, sizeof(ordered[0]), compare_values);
    stats->total = total;
    stats->mean = total / n;
    stats->median = ordered[(n - 1) * 50 / 100];
    stats->min = ordered[0];
    stats->max = ordered[n - 1];
    stats->p90 = ordered[(n - 1) * 90 / 100];
}

void met_report(const Registry *registry, const char *metric, const char *cls,
                MetStats *stats, RankRow *outliers, int *nout, int cap)
{
    const Feed *ordered[MAX_FEEDS];
    int64_t values[MAX_FEEDS];
    int count = reg_ordered(registry, ordered, MAX_FEEDS);
    int index;
    for (index = 0; index < count; index += 1) {
        values[index] = srch_value(ordered[index], metric, cls);
    }
    met_rollup(values, count, stats);
    *nout = srch_outliers(registry, metric, cls, stats->mean, outliers, cap);
    stats->outliers = *nout;
}

void met_filter_header(int64_t matched, char *dst, size_t cap)
{
    snprintf(dst, cap, "FILTER matched=%lld", (long long)matched);
}

void met_feed_row(const Feed *feed, int64_t count, int64_t dwell, int64_t motion,
                  char *dst, size_t cap)
{
    snprintf(dst, cap,
             "FEED cam=%s zone=%s fps=%lld conf=%lld windows=%lld "
             "count=%lld dwell=%lld motion=%lld alerts=%lld",
             feed->id, feed->zone, (long long)feed->fps, (long long)feed->conf,
             (long long)feed->windows, (long long)count, (long long)dwell,
             (long long)motion, (long long)feed->alerts);
}

void met_leaderboard_header(const char *metric, int64_t ranked, char *dst, size_t cap)
{
    snprintf(dst, cap, "LEADERBOARD metric=%s ranked=%lld", metric, (long long)ranked);
}

void met_rank(int64_t position, const RankRow *row, char *dst, size_t cap)
{
    snprintf(dst, cap, "RANK pos=%lld cam=%s value=%lld",
             (long long)position, row->cam, (long long)row->value);
}

void met_report_line(const char *metric, const MetStats *stats, char *dst, size_t cap)
{
    if (stats->samples == 0) {
        snprintf(dst, cap, "REPORT metric=%s samples=0", metric);
        return;
    }
    snprintf(dst, cap,
             "REPORT metric=%s samples=%lld total=%lld mean=%lld median=%lld "
             "min=%lld max=%lld p90=%lld outliers=%lld",
             metric, (long long)stats->samples, (long long)stats->total,
             (long long)stats->mean, (long long)stats->median,
             (long long)stats->min, (long long)stats->max,
             (long long)stats->p90, (long long)stats->outliers);
}

void met_outlier(const RankRow *row, char *dst, size_t cap)
{
    snprintf(dst, cap, "OUTLIER cam=%s value=%lld", row->cam, (long long)row->value);
}
