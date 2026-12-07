#include "common.h"

static int value_order(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t median_of(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static int64_t nearest_rank(const int64_t *values, int count,
                            int64_t numerator, int64_t denominator)
{
    if (count == 0) {
        return 0;
    }
    int64_t index = (numerator * count + denominator - 1) / denominator - 1;
    return values[(int)index];
}

void met_evaluate(const Registry *registry, int64_t hour, int64_t alerts,
                  ReportStats *stats)
{
    Segment segments[MAX_SEGMENTS];
    int64_t values[MAX_SEGMENTS];
    int count = reg_open_segments(registry, segments, MAX_SEGMENTS);
    int64_t total_delay = 0;
    for (int i = 0; i < count; i++) {
        values[i] = dom_predict(&segments[i], hour).delay;
        total_delay += values[i];
    }
    qsort(values, (size_t)count, sizeof(int64_t), value_order);
    memset(stats, 0, sizeof(*stats));
    stats->total = reg_count(registry);
    stats->open = count;
    stats->closed = stats->total - count;
    stats->alerts = alerts;
    stats->mean_tenths = count == 0 ? 0 : total_delay * 10 / count;
    stats->median = median_of(values, count);
    stats->p90 = nearest_rank(values, count, 9, 10);
    stats->max_delay = count == 0 ? 0 : values[count - 1];
    for (int i = 0; i < count; i++) {
        if (values[i] >= 300) {
            stats->congested++;
        }
    }
}

void met_format_filter(char *out, size_t cap, const char *corridor,
                       int64_t hour, int64_t max_delay,
                       const FilterResult *result)
{
    size_t used = (size_t)snprintf(out, cap,
        "FILTER corridor=%s hour=%" PRId64 " max_delay=%" PRId64
        " count=%d ids=", corridor, hour, max_delay, result->count);
    if (used >= cap) {
        return;
    }
    if (result->count == 0) {
        snprintf(out + used, cap - used, "-");
        return;
    }
    for (int i = 0; i < result->count && used < cap; i++) {
        int written = snprintf(out + used, cap - used, "%s%s",
                               i == 0 ? "" : ",", result->rows[i].id);
        if (written < 0) {
            return;
        }
        used += (size_t)written;
    }
}

void met_format_board_head(char *out, size_t cap, int64_t hour,
                           int64_t limit, const Board *board)
{
    snprintf(out, cap,
             "LEADERBOARD hour=%" PRId64 " k=%" PRId64
             " count=%d total=%" PRId64,
             hour, limit, board->count, board->total);
}

void met_format_rank(char *out, size_t cap, int rank, const RankRow *row)
{
    snprintf(out, cap, "RANK rank=%d id=%s delay_sec=%" PRId64 " level=%s",
             rank, row->id, row->delay, row->level);
}

void met_format_report(char *out, size_t cap, int64_t hour,
                       const ReportStats *stats)
{
    snprintf(out, cap,
        "REPORT hour=%" PRId64 " total=%" PRId64 " open=%" PRId64
        " closed=%" PRId64 " alerts=%" PRId64
        " mean_delay_tenths=%" PRId64 " median_delay=%" PRId64
        " p90_delay=%" PRId64 " max_delay=%" PRId64
        " congested=%" PRId64,
        hour, stats->total, stats->open, stats->closed, stats->alerts,
        stats->mean_tenths, stats->median, stats->p90, stats->max_delay,
        stats->congested);
}
