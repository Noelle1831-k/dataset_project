#include "common.h"

typedef struct {
    const char *name;
    int64_t value;
} Rank;

static int compare_values(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

bool met_evaluate(const Track *track, Stats *stats)
{
    if (track->key_count == 0) {
        return false;
    }
    int64_t values[MAX_KEYS];
    int64_t total = 0;
    for (int i = 0; i < track->key_count; ++i) {
        values[i] = track->keys[i].value;
        total += values[i];
    }
    qsort(values, (size_t)track->key_count, sizeof(int64_t), compare_values);
    stats->count = track->key_count;
    stats->min = values[0];
    stats->max = values[track->key_count - 1];
    stats->mean = total / stats->count;
    if (stats->count % 2 == 1) {
        stats->median = values[stats->count / 2];
    } else {
        stats->median = (values[stats->count / 2 - 1] +
                         values[stats->count / 2]) / 2;
    }
    stats->p90 = values[(stats->count - 1) * 90 / 100];
    stats->span = stats->max - stats->min;
    stats->score = (stats->mean + stats->median + stats->p90) / 3;
    return true;
}

StatusCode met_report(const Registry *registry, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"track"};
    static const char *const required[] = {"track"};
    StatusCode status = lex_validate_args(args, allowed, 1, required, 1);
    if (status != ST_OK) return status;
    char name[MAX_NAME + 1];
    status = lex_decode_name(lex_arg_get(args, "track"), name);
    if (status != ST_OK) return status;
    const Track *track = reg_find_const(registry, name);
    if (track == NULL) return ST_NOT_FOUND;
    Stats stats;
    if (!met_evaluate(track, &stats)) return ST_EMPTY;
    if (!lines_push(out, "REPORT track=%s count=%" PRId64 " min=%" PRId64
                    " max=%" PRId64 " mean=%" PRId64 " median=%" PRId64
                    " p90=%" PRId64 " score=%" PRId64, name, stats.count,
                    stats.min, stats.max, stats.mean, stats.median,
                    stats.p90, stats.score)) {
        return ST_INTERNAL;
    }
    return ST_OK;
}

static int compare_ranks(const void *left_ptr, const void *right_ptr)
{
    const Rank *left = left_ptr;
    const Rank *right = right_ptr;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

StatusCode met_leaderboard(const Registry *registry, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"metric", "limit"};
    static const char *const required[] = {"metric"};
    static const char *const METRICS[] = {"count", "span", "mean", "score"};
    StatusCode status = lex_validate_args(args, allowed, 2, required, 1);
    if (status != ST_OK) return status;
    int metric = 0;
    status = lex_decode_enum(lex_arg_get(args, "metric"), METRICS, 4, &metric);
    if (status != ST_OK) return status;
    int64_t limit = 3;
    status = lex_decode_int(lex_arg_get(args, "limit") == NULL ? "3" :
                            lex_arg_get(args, "limit"), 1, 32, &limit);
    if (status != ST_OK) return status;
    Rank ranks[MAX_TRACKS];
    for (int i = 0; i < registry->count; ++i) {
        Stats stats;
        int64_t value = 0;
        if (met_evaluate(&registry->tracks[i], &stats)) {
            if (metric == 0) value = stats.count;
            else if (metric == 1) value = stats.span;
            else if (metric == 2) value = stats.mean;
            else value = stats.score;
        }
        ranks[i].name = registry->tracks[i].name;
        ranks[i].value = value;
    }
    qsort(ranks, (size_t)registry->count, sizeof(Rank), compare_ranks);
    int selected = registry->count;
    if (selected > limit) selected = (int)limit;
    if (!lines_push(out, "LEADERBOARD metric=%s", METRICS[metric])) {
        return ST_INTERNAL;
    }
    for (int i = 0; i < selected; ++i) {
        if (!lines_push(out, "RANK %d track=%s value=%" PRId64, i + 1,
                        ranks[i].name, ranks[i].value)) {
            return ST_INTERNAL;
        }
    }
    return ST_OK;
}
