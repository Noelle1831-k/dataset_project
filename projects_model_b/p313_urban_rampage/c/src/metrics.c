#include "common.h"

static int met_cmp(const void *left, const void *right) {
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

void met_score_list(const Registry *reg, int64_t *values, int *count) {
    int i;
    for (i = 0; i < reg->count; i += 1) {
        values[i] = reg->items[i].score;
    }
    *count = reg->count;
}

int64_t met_mean(const int64_t *values, int count) {
    int i;
    int64_t total = 0;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_ENTITIES];
    int i;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), met_cmp);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return ordered[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int numerator, int denominator) {
    int64_t ordered[MAX_ENTITIES];
    int i;
    int idx;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), met_cmp);
    idx = (count * numerator) / denominator;
    if (idx >= count) {
        idx = count - 1;
    }
    return ordered[idx];
}

int64_t met_outliers(const int64_t *values, int count) {
    int i;
    int64_t limit;
    int64_t found = 0;
    if (count == 0) {
        return 0;
    }
    limit = met_mean(values, count) + 15;
    for (i = 0; i < count; i += 1) {
        if (values[i] > limit) {
            found += 1;
        }
    }
    return found;
}

void met_render_rollup(const Registry *reg, LineBuf *out) {
    int64_t values[MAX_ENTITIES];
    int count = 0;
    int64_t total = 0;
    int i;
    met_score_list(reg, values, &count);
    for (i = 0; i < count; i += 1) {
        total += values[i];
    }
    lb_add(out, "OK REPORT vigilantes=%d score=%lld captures=%lld heat=%lld budget=%lld mean=%lld median=%lld p90=%lld outliers=%lld",
           reg_count(reg), (long long)total, (long long)reg_total_captures(reg),
           (long long)reg_total_heat(reg), (long long)reg->campaign.budget,
           (long long)met_mean(values, count), (long long)met_median(values, count),
           (long long)met_percentile(values, count, 9, 10),
           (long long)met_outliers(values, count));
}

void met_render_individual(const Vigilante *vig, LineBuf *out) {
    lb_add(out, "OK REPORT id=%s skill=%lld stealth=%lld weapon=%lld score=%lld captures=%lld heat=%lld deployments=%lld status=%s",
           vig->vid, (long long)vig->skill, (long long)vig->stealth,
           (long long)vig->weapon, (long long)vig->score, (long long)vig->captures,
           (long long)vig->heat, (long long)vig->deployments, dom_status(vig));
}
