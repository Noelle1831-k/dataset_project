#include "common.h"

static int compare_rank(const void *left, const void *right)
{
    const RankRow *first = (const RankRow *)left;
    const RankRow *second = (const RankRow *)right;
    if (first->value != second->value) {
        return first->value > second->value ? -1 : 1;
    }
    return strcmp(first->cam, second->cam);
}

int64_t srch_value(const Feed *feed, const char *metric, const char *cls)
{
    int64_t values[3];
    dom_totals(feed, cls, values);
    if (strcmp(metric, "dwell") == 0) {
        return values[1];
    }
    if (strcmp(metric, "motion") == 0) {
        return values[2];
    }
    return values[0];
}

int srch_filter(const Registry *registry, const char *zone, const char *cls,
                const int64_t *min_dwell, const int64_t *max_conf,
                FilterRow *rows, int cap)
{
    const Feed *ordered[MAX_FEEDS];
    int count = reg_ordered(registry, ordered, MAX_FEEDS);
    int used = 0;
    int index;
    for (index = 0; index < count; index += 1) {
        const Feed *feed = ordered[index];
        int64_t values[3];
        if (zone != NULL && strcmp(feed->zone, zone) != 0) {
            continue;
        }
        if (max_conf != NULL && feed->conf > *max_conf) {
            continue;
        }
        dom_totals(feed, cls, values);
        if (min_dwell != NULL && values[1] < *min_dwell) {
            continue;
        }
        if (used >= cap) {
            break;
        }
        rows[used].feed = feed;
        rows[used].count = values[0];
        rows[used].dwell = values[1];
        rows[used].motion = values[2];
        used += 1;
    }
    return used;
}

int srch_leaderboard(const Registry *registry, const char *metric, int64_t k,
                     const char *zone, const char *cls, RankRow *rows, int cap)
{
    const Feed *ordered[MAX_FEEDS];
    int count = reg_ordered(registry, ordered, MAX_FEEDS);
    int used = 0;
    int index;
    for (index = 0; index < count; index += 1) {
        const Feed *feed = ordered[index];
        int64_t value;
        if (zone != NULL && strcmp(feed->zone, zone) != 0) {
            continue;
        }
        value = srch_value(feed, metric, cls);
        if (value <= 0 || used >= cap) {
            continue;
        }
        snprintf(rows[used].cam, sizeof(rows[used].cam), "%s", feed->id);
        rows[used].value = value;
        used += 1;
    }
    qsort(rows, (size_t)used, sizeof(rows[0]), compare_rank);
    if ((int64_t)used > k) {
        used = (int)k;
    }
    return used;
}

int srch_outliers(const Registry *registry, const char *metric, const char *cls,
                  int64_t mean, RankRow *rows, int cap)
{
    const Feed *ordered[MAX_FEEDS];
    int count = reg_ordered(registry, ordered, MAX_FEEDS);
    int used = 0;
    int index;
    int64_t limit;
    if (mean <= 0) {
        return 0;
    }
    limit = 2 * mean;
    for (index = 0; index < count; index += 1) {
        const Feed *feed = ordered[index];
        int64_t value = srch_value(feed, metric, cls);
        if (value <= limit || used >= cap) {
            continue;
        }
        snprintf(rows[used].cam, sizeof(rows[used].cam), "%s", feed->id);
        rows[used].value = value;
        used += 1;
    }
    qsort(rows, (size_t)used, sizeof(rows[0]), compare_rank);
    return used;
}
