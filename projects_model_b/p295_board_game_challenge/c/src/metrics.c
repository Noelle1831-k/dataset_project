#include "common.h"

void met_score(const Challenge *challenge, char *out, size_t capacity) {
    snprintf(out, capacity,
             "SCORE id=%s status=%s score=%d weight=%d weighted=%d progress=%d stars=%d",
             challenge->cid, challenge->status, challenge->score, dom_weight(challenge),
             dom_weighted(challenge), dom_progress(challenge), dom_stars(challenge));
}

void met_query_header(int count, char *out, size_t capacity) {
    snprintf(out, capacity, "QUERY count=%d", count);
}

void met_rank(int rank, const Challenge *challenge, char *out, size_t capacity) {
    snprintf(out, capacity, "RANK %d id=%s weighted=%d score=%d status=%s",
             rank, challenge->cid, dom_weighted(challenge), challenge->score, challenge->status);
}

static int int_compare(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_stats(const Registry *registry, char *out, size_t capacity) {
    int values[MAX_CHALLENGES];
    int total = registry->count;
    int64_t sum = 0;
    for (int i = 0; i < total; ++i) {
        values[i] = dom_weighted(&registry->items[i]);
        sum += values[i];
    }
    qsort(values, (size_t)total, sizeof(int), int_compare);
    const int mean = total == 0 ? 0 : (int)(sum / total);
    int median = 0;
    int p90 = 0;
    const char *best = "none";
    if (total > 0) {
        const int middle = total / 2;
        median = total % 2 == 1 ? values[middle] : (values[middle - 1] + values[middle]) / 2;
        const int rank = (9 * total + 9) / 10;
        p90 = values[rank - 1];
        const Challenge *winner = &registry->items[0];
        for (int i = 1; i < total; ++i) {
            const Challenge *item = &registry->items[i];
            const bool better = dom_weighted(item) > dom_weighted(winner) ||
                (dom_weighted(item) == dom_weighted(winner) &&
                 (item->moves < winner->moves ||
                  (item->moves == winner->moves && strcmp(item->cid, winner->cid) < 0)));
            if (better) winner = item;
        }
        best = winner->cid;
    }
    snprintf(out, capacity,
             "STATS total=%d active=%d completed=%d failed=%d mean=%d median=%d p90=%d best=%s",
             total, reg_count_status(registry, "active"), reg_count_status(registry, "completed"),
             reg_count_status(registry, "failed"), mean, median, p90, best);
}
