#include "common.h"

void out_add(Output *out, const char *format, ...) {
    if (out->count >= OUTPUT_MAX_LINES) return;
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUTPUT_LINE_CAP, format, args);
    va_end(args);
    ++out->count;
}

static int compare_price(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int compare_rating(const void *left, const void *right) {
    return compare_price(left, right);
}

static int64_t mean_price(const Dish *dishes, size_t count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) total += dishes[index].price;
    return total / (int64_t)count;
}

static int64_t median_price(const Dish *dishes, size_t count) {
    if (count == 0) return 0;
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) return 0;
    for (size_t index = 0; index < count; ++index) values[index] = dishes[index].price;
    qsort(values, count, sizeof(int64_t), compare_price);
    const int64_t result = values[(count - 1) / 2];
    free(values);
    return result;
}

static int64_t p90_rating(const Dish *dishes, size_t count) {
    if (count == 0) return 0;
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) return 0;
    for (size_t index = 0; index < count; ++index) values[index] = dishes[index].rating;
    qsort(values, count, sizeof(int64_t), compare_rating);
    const size_t index = (size_t)((9 * (int64_t)count + 9) / 10) - 1;
    const int64_t result = values[index];
    free(values);
    return result;
}

static const char *top_cuisine(const Dish *dishes, size_t count) {
    if (count == 0) return "-";
    const char *best = "-";
    int64_t best_count = -1;
    for (size_t index = 0; index < count; ++index) {
        int64_t frequency = 0;
        for (size_t other = 0; other < count; ++other) {
            if (strcmp(dishes[index].cuisine, dishes[other].cuisine) == 0) ++frequency;
        }
        if (frequency > best_count ||
            (frequency == best_count && strcmp(dishes[index].cuisine, best) < 0)) {
            best = dishes[index].cuisine;
            best_count = frequency;
        }
    }
    return best;
}

static const char *top_value(const Dish *dishes, size_t count) {
    if (count == 0) return "-";
    const Dish *best = &dishes[0];
    for (size_t index = 1; index < count; ++index) {
        const int64_t value = dom_value(&dishes[index]);
        const int64_t best_value = dom_value(best);
        if (value > best_value ||
            (value == best_value && strcmp(dishes[index].id, best->id) < 0)) {
            best = &dishes[index];
        }
    }
    return best->id;
}

void met_report(const Registry *reg, const Journal *journal, Output *out) {
    const Dish *dishes = reg->dishes.rows;
    const size_t count = reg->dishes.count;
    int64_t active = 0;
    int64_t premium = 0;
    for (size_t index = 0; index < count; ++index) {
        if (dishes[index].active == 1) ++active;
        if (dom_is_premium(&dishes[index])) ++premium;
    }
    out_add(out,
            "REPORT dishes=%zu active=%" PRId64 " plans=%zu premium=%" PRId64
            " avg_price=%" PRId64 " median_price=%" PRId64 " p90_rating=%" PRId64
            " top_cuisine=%s top_value=%s mutations=%" PRId64
            " rollbacks=%" PRId64 " commands=%" PRId64,
            count, active, reg->plans.count, premium,
            mean_price(dishes, count), median_price(dishes, count),
            p90_rating(dishes, count), top_cuisine(dishes, count),
            top_value(dishes, count), reg->mutations, journal->rollbacks,
            reg->commands);
}
