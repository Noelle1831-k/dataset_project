#include "common.h"

typedef struct {
    i64 mean;
    i64 median;
    i64 p90;
    i64 best;
} Stats;

static int compare_i64(const void *left, const void *right)
{
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static Stats met_summarize(i64 *values, int count)
{
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    if (count == 0) {
        return stats;
    }
    qsort(values, (size_t)count, sizeof(i64), compare_i64);
    i64 total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    stats.mean = total / count;
    if (count % 2 == 1) {
        stats.median = values[count / 2];
    } else {
        stats.median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    i64 index = ((i64)count - 1) * 9 / 10;
    stats.p90 = values[index];
    stats.best = values[count - 1];
    return stats;
}

StatusCode met_report(const Registry *registry, const Args *args)
{
    const char *required[] = {"athlete"};
    if (!lex_exact(args, required, 1)) {
        return ST_SYNTAX;
    }
    const char *athlete_id = lex_get(args, "athlete");
    if (!dom_valid_token(athlete_id)) {
        return ST_ARG;
    }
    if (reg_get_athlete(registry, athlete_id) == NULL) {
        return ST_NOT_FOUND;
    }
    Aggregate aggregate = reg_aggregate(registry, athlete_id);
    i64 ratings[REG_MAX_RECORDS];
    i64 impacts[REG_MAX_RECORDS];
    int count = 0;
    for (int index = 0; index < registry->record_count; index++) {
        const Record *record = &registry->records[index];
        if (strcmp(record->athlete, athlete_id) != 0) {
            continue;
        }
        ratings[count] = record->rating;
        impacts[count] = dom_impact(record);
        count++;
    }
    Stats rating = met_summarize(ratings, count);
    Stats score = met_summarize(impacts, count);
    i64 outliers = 0;
    for (int index = 0; index < count; index++) {
        if (impacts[index] > 2 * score.mean) {
            outliers++;
        }
    }
    printf("OK REPORT athlete=%s games=%" PRId64 "\n", athlete_id, aggregate.games);
    printf("SUMMARY goals=%" PRId64 " assists=%" PRId64 " minutes=%" PRId64
           " score=%" PRId64 "\n", aggregate.goals, aggregate.assists,
           aggregate.minutes, aggregate.score);
    printf("METRIC rating mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " best=%" PRId64 "\n", rating.mean, rating.median, rating.p90, rating.best);
    printf("METRIC impact mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " best=%" PRId64 "\n", score.mean, score.median, score.p90, score.best);
    printf("FLAG outliers=%" PRId64 "\n", outliers);
    return ST_OK;
}
