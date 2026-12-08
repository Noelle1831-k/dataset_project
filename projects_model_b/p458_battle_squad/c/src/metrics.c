#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[MAX_UNITS];
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    return ordered[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[MAX_UNITS];
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int index = (count - 1) * percent / 100;
    return ordered[index];
}

int met_outliers(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ceiling = met_mean(values, count) + 100;
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (values[i] > ceiling) {
            total++;
        }
    }
    return total;
}

int64_t met_winrate_bp(int64_t wins, int64_t losses) {
    int64_t games = wins + losses;
    return games == 0 ? 0 : wins * 10000 / games;
}

void met_render_stats(const Registry *reg, const Battle *battle) {
    int64_t powers[MAX_UNITS];
    for (int i = 0; i < reg->count; i++) {
        powers[i] = reg->units[i].power;
    }
    int64_t mean = met_mean(powers, reg->count);
    int64_t median = met_median(powers, reg->count);
    int64_t p90 = met_percentile(powers, reg->count, 90);
    int64_t low = 0;
    int64_t high = 0;
    if (reg->count > 0) {
        low = powers[0];
        high = powers[0];
        for (int i = 1; i < reg->count; i++) {
            if (powers[i] < low) low = powers[i];
            if (powers[i] > high) high = powers[i];
        }
    }
    int outliers = met_outliers(powers, reg->count);
    int64_t rate = met_winrate_bp(battle->wins, battle->losses);
    printf("STATS units=%d active=%d wins=%" PRId64 " losses=%" PRId64
           " winrate_bp=%" PRId64 " total_score=%" PRId64 " best_score=%" PRId64 "\n",
           reg->count, reg_active_count(reg), battle->wins, battle->losses, rate,
           battle->total_score, battle->best_score);
    printf("POWER mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " min=%" PRId64 " max=%" PRId64 " outliers=%d\n",
           mean, median, p90, low, high, outliers);
}
