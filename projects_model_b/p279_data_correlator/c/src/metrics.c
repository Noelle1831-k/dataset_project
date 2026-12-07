#include "common.h"

#include <math.h>

int64_t met_round_div(int64_t numerator, int64_t denominator) {
    int64_t sign;
    int64_t magnitude;
    int64_t base;
    if (denominator == 0) {
        return 0;
    }
    sign = numerator < 0 ? -1 : 1;
    magnitude = numerator < 0 ? -numerator : numerator;
    base = denominator > 0 ? denominator : -denominator;
    return sign * ((magnitude + base / 2) / base);
}

bool met_pearson(const int64_t *left, int left_count,
                 const int64_t *right, int right_count,
                 int64_t *coeff, Error *error) {
    int count = left_count < right_count ? left_count : right_count;
    int64_t sum_x = 0;
    int64_t sum_y = 0;
    int64_t sum_xx = 0;
    int64_t sum_yy = 0;
    int64_t sum_xy = 0;
    int64_t numerator;
    int64_t den_x;
    int64_t den_y;
    double ratio;
    int64_t magnitude;
    int index;
    for (index = 0; index < count; index += 1) {
        int64_t x = left[index];
        int64_t y = right[index];
        sum_x += x;
        sum_y += y;
        sum_xx += x * x;
        sum_yy += y * y;
        sum_xy += x * y;
    }
    numerator = (int64_t)count * sum_xy - sum_x * sum_y;
    den_x = (int64_t)count * sum_xx - sum_x * sum_x;
    den_y = (int64_t)count * sum_yy - sum_y * sum_y;
    if (den_x <= 0 || den_y <= 0) {
        err_set(error, "ZERO_VAR");
        return false;
    }
    ratio = (double)numerator / sqrt((double)den_x * (double)den_y);
    magnitude = (int64_t)(fabs(ratio) * 10000.0 + 0.5);
    if (magnitude > 10000) {
        magnitude = 10000;
    }
    *coeff = ratio >= 0.0 ? magnitude : -magnitude;
    return true;
}

typedef struct {
    int64_t value;
    int index;
} RankPair;

static int compare_pairs(const void *left, const void *right) {
    const RankPair *a = (const RankPair *)left;
    const RankPair *b = (const RankPair *)right;
    if (a->value < b->value) {
        return -1;
    }
    if (a->value > b->value) {
        return 1;
    }
    if (a->index < b->index) {
        return -1;
    }
    if (a->index > b->index) {
        return 1;
    }
    return 0;
}

static void mid_ranks(const int64_t *values, int count, int64_t *doubled) {
    RankPair ordered[DC_MAX_SAMPLES];
    int cursor = 0;
    int index;
    for (index = 0; index < count; index += 1) {
        ordered[index].value = values[index];
        ordered[index].index = index;
    }
    qsort(ordered, (size_t)count, sizeof(RankPair), compare_pairs);
    while (cursor < count) {
        int endpoint = cursor;
        int slot;
        int64_t size;
        int64_t position_sum;
        int64_t midrank;
        while (endpoint + 1 < count && ordered[endpoint + 1].value == ordered[cursor].value) {
            endpoint += 1;
        }
        size = (int64_t)(endpoint - cursor + 1);
        position_sum = ((int64_t)cursor + 1 + (int64_t)endpoint + 1) * size / 2;
        midrank = 2 * position_sum / size;
        for (slot = cursor; slot <= endpoint; slot += 1) {
            doubled[ordered[slot].index] = midrank;
        }
        cursor = endpoint + 1;
    }
}

bool met_spearman(const int64_t *left, int left_count,
                  const int64_t *right, int right_count,
                  int64_t *coeff, Error *error) {
    int count = left_count < right_count ? left_count : right_count;
    int64_t left_rank[DC_MAX_SAMPLES];
    int64_t right_rank[DC_MAX_SAMPLES];
    int64_t left_min;
    int64_t left_max;
    int64_t right_min;
    int64_t right_max;
    int64_t sum_half = 0;
    int64_t denominator;
    int64_t numerator;
    int index;
    mid_ranks(left, count, left_rank);
    mid_ranks(right, count, right_rank);
    left_min = left_rank[0];
    left_max = left_rank[0];
    right_min = right_rank[0];
    right_max = right_rank[0];
    for (index = 1; index < count; index += 1) {
        if (left_rank[index] < left_min) left_min = left_rank[index];
        if (left_rank[index] > left_max) left_max = left_rank[index];
        if (right_rank[index] < right_min) right_min = right_rank[index];
        if (right_rank[index] > right_max) right_max = right_rank[index];
    }
    if (left_min == left_max || right_min == right_max) {
        err_set(error, "ZERO_VAR");
        return false;
    }
    for (index = 0; index < count; index += 1) {
        int64_t delta = left_rank[index] - right_rank[index];
        sum_half += delta * delta;
    }
    denominator = (int64_t)count * ((int64_t)count * count - 1);
    numerator = 2 * denominator - 3 * sum_half;
    *coeff = met_round_div(numerator * 10000, 2 * denominator);
    if (*coeff < -10000) *coeff = -10000;
    if (*coeff > 10000) *coeff = 10000;
    return true;
}

bool met_correlate(const Series *left, const Series *right,
                   const char *method, int64_t *coeff, Error *error) {
    int shared = left->sample_count < right->sample_count
        ? left->sample_count : right->sample_count;
    if (shared < 3) {
        err_set(error, "SAMPLE");
        return false;
    }
    if (strcmp(method, "spearman") == 0) {
        return met_spearman(left->samples, left->sample_count,
                            right->samples, right->sample_count, coeff, error);
    }
    return met_pearson(left->samples, left->sample_count,
                       right->samples, right->sample_count, coeff, error);
}

static int compare_values(const void *left, const void *right) {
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

static int64_t percentile(const int64_t *ordered, int64_t count, int64_t percent) {
    int64_t position = (percent * count + 99) / 100;
    if (position < 1) position = 1;
    if (position > count) position = count;
    return ordered[position - 1];
}

SampleStats met_describe(const int64_t *values, int count) {
    SampleStats stats;
    int64_t ordered[DC_MAX_SAMPLES];
    int index;
    memset(&stats, 0, sizeof(stats));
    stats.n = (int64_t)count;
    if (count == 0) {
        return stats;
    }
    for (index = 0; index < count; index += 1) {
        ordered[index] = values[index];
        stats.sum += values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    stats.min_value = ordered[0];
    stats.max_value = ordered[count - 1];
    stats.mean_bp = met_round_div(stats.sum * 10000, stats.n);
    if (stats.n % 2 == 1) {
        stats.median_bp = ordered[stats.n / 2] * 10000;
    } else {
        stats.median_bp = (ordered[stats.n / 2 - 1] + ordered[stats.n / 2]) * 5000;
    }
    stats.p25_bp = percentile(ordered, stats.n, 25) * 10000;
    stats.p75_bp = percentile(ordered, stats.n, 75) * 10000;
    return stats;
}

void met_format_correlation(const Series *left, const Series *right,
                            const char *method, int64_t coeff,
                            char *out, size_t cap) {
    int count = left->sample_count < right->sample_count
        ? left->sample_count : right->sample_count;
    snprintf(out, cap,
             "OK CORRELATE a=%s b=%s method=%s n=%d coeff=%" PRId64
             " strength=%s direction=%s",
             left->ident, right->ident, method, count, coeff,
             dom_strength(coeff), dom_direction(coeff));
}

void met_format_report(const Series *series, char *out, size_t cap) {
    SampleStats stats = met_describe(series->samples, series->sample_count);
    snprintf(out, cap,
             "OK REPORT id=%s name=%s group=%c n=%" PRId64 " sum=%" PRId64
             " min=%" PRId64 " max=%" PRId64 " mean_bp=%" PRId64
             " median_bp=%" PRId64 " p25_bp=%" PRId64 " p75_bp=%" PRId64,
             series->ident, series->name, series->group, stats.n, stats.sum,
             stats.min_value, stats.max_value, stats.mean_bp, stats.median_bp,
             stats.p25_bp, stats.p75_bp);
}

void met_format_rank_header(const char *anchor, const char *method,
                            int count, char *out, size_t cap) {
    snprintf(out, cap, "OK RANK anchor=%s method=%s count=%d",
             anchor, method, count);
}

void met_format_rank_row(int position, const char *ident, int64_t coeff,
                         char *out, size_t cap) {
    snprintf(out, cap, "%d id=%s coeff=%" PRId64 " strength=%s",
             position, ident, coeff, dom_strength(coeff));
}
