#include "common.h"

static int compare_values(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_coverage(size_t played, int64_t cells) {
    if (cells <= 0) {
        return 0;
    }
    return (int64_t)played * 10000 / cells;
}

EvalResult met_eval_state(const Engine *engine) {
    EvalResult result;
    result.score = engine->score;
    result.coverage_bp = met_coverage(
        reg_played_count(&engine->registry),
        (int64_t)engine->rows * engine->cols);
    if (engine->goal == 0) {
        result.progress_bp = 10000;
    } else if (engine->score <= 0) {
        result.progress_bp = 0;
    } else {
        result.progress_bp = engine->score * 10000 / engine->goal;
        if (result.progress_bp > 10000) {
            result.progress_bp = 10000;
        }
    }
    result.budget_used = engine->budget - engine->remaining;
    result.moves = engine->moves;
    result.goal_met = engine->score >= engine->goal ? 1 : 0;
    return result;
}

void met_print_eval(const EvalResult *result, FILE *out) {
    fprintf(out, "OK EVAL score=%lld coverage_bp=%lld progress_bp=%lld "
            "budget_used=%lld moves=%d goal_met=%d\n",
            (long long)result->score, (long long)result->coverage_bp,
            (long long)result->progress_bp, (long long)result->budget_used,
            result->moves, result->goal_met);
}

int64_t met_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    const size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, size_t count, int percentile) {
    if (count == 0) {
        return 0;
    }
    const size_t rank = (size_t)(((int64_t)percentile * (int64_t)count + 99)
                                 / 100);
    size_t index = rank == 0 ? 0 : rank - 1;
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

StatsResult met_stats_state(const Engine *engine) {
    int64_t values[MAX_PIECES];
    size_t count = 0;
    StatsResult result;
    for (int i = 0; i < engine->registry.count; ++i) {
        values[count] = engine->registry.items[i].value;
        ++count;
    }
    qsort(values, count, sizeof(int64_t), compare_values);
    result.pieces = count;
    result.staged = reg_status_count(&engine->registry, PIECE_STAGED);
    result.played = reg_status_count(&engine->registry, PIECE_PLAYED);
    int64_t total = 0;
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    result.mean = count == 0 ? 0 : total / (int64_t)count;
    result.median = met_median(values, count);
    result.p90 = met_percentile(values, count, 90);
    result.minimum = count == 0 ? 0 : values[0];
    result.maximum = count == 0 ? 0 : values[count - 1];
    result.score = engine->score;
    result.coverage_bp = met_coverage(
        reg_played_count(&engine->registry),
        (int64_t)engine->rows * engine->cols);
    return result;
}

void met_print_stats(const StatsResult *result, FILE *out) {
    fprintf(out, "OK STATS pieces=%zu staged=%zu played=%zu "
            "mean_value=%lld median_value=%lld p90_value=%lld "
            "min_value=%lld max_value=%lld score=%lld coverage_bp=%lld\n",
            result->pieces, result->staged, result->played,
            (long long)result->mean, (long long)result->median,
            (long long)result->p90, (long long)result->minimum,
            (long long)result->maximum, (long long)result->score,
            (long long)result->coverage_bp);
}
