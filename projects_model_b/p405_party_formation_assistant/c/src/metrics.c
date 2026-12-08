#include "common.h"

static int met_cmp_int64(const void *left, const void *right) {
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

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_cmp_int64);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void met_build_stats(const Registry *reg, Stats *out) {
    int64_t powers[MAX_CHARS];
    int64_t syncs[MAX_CHARS];
    int count = 0;
    for (int i = 0; i < reg->char_count; ++i) {
        if (!reg->chars[i].active) {
            continue;
        }
        powers[count] = reg->chars[i].power;
        syncs[count] = reg->chars[i].synergy;
        ++count;
    }
    memset(out, 0, sizeof(*out));
    out->chars = (int64_t)count;
    out->parties = (int64_t)reg_count_parties(reg);
    out->mean_power = met_mean(powers, count);
    out->median_power = met_median(powers, count);
    out->mean_sync = met_mean(syncs, count);
    Entry best;
    if (srch_top_entry(reg, &best)) {
        out->top_score = best.score;
        snprintf(out->top_pid, sizeof(out->top_pid), "%s", best.pid);
    } else {
        snprintf(out->top_pid, sizeof(out->top_pid), "NONE");
    }
}

void met_render_stats(const Stats *stats, char *buf, size_t cap) {
    snprintf(buf, cap,
             "OK STATS chars=%" PRId64 " parties=%" PRId64 " mean_power=%" PRId64
             " median_power=%" PRId64 " mean_sync=%" PRId64 " top_score=%" PRId64 " top_pid=%s",
             stats->chars, stats->parties, stats->mean_power, stats->median_power,
             stats->mean_sync, stats->top_score, stats->top_pid);
}

void met_render_rank(int index, const Entry *entry, char *buf, size_t cap) {
    snprintf(buf, cap, "RANK %d pid=%s score=%" PRId64 " roles=%" PRId64 " harmony=%" PRId64, index,
             entry->pid, entry->score, entry->roles, entry->harmony);
}
