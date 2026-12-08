#include "common.h"

void ob_init(OutBuf *out) {
    out->len = 0;
    out->overflow = false;
    out->text[0] = '\0';
}

void ob_line(OutBuf *out, const char *fmt, ...) {
    char line[LINE_CAP];
    va_list args;
    size_t need = 0;
    if (out->overflow) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    need = strlen(line);
    if (out->len + need + 2 > OUT_CAP) {
        out->overflow = true;
        return;
    }
    memcpy(out->text + out->len, line, need);
    out->len += need;
    out->text[out->len] = '\n';
    out->len += 1;
    out->text[out->len] = '\0';
}

void met_rollup(const Dungeon *dungeon, Rollup *info) {
    RoomRef rooms[MAX_ROOMS];
    int total = srch_filled(dungeon, rooms, MAX_ROOMS);
    int index = 0;
    info->depth = (int64_t)dungeon->depth;
    info->filled = (int64_t)total;
    info->threat_sum = 0;
    info->reward_sum = 0;
    info->threat_avg = 0;
    info->reward_avg = 0;
    for (; index < total; index += 1) {
        info->threat_sum += rooms[index].room->threat;
        info->reward_sum += rooms[index].room->reward;
    }
    if (total > 0) {
        info->threat_avg = info->threat_sum / (int64_t)total;
        info->reward_avg = info->reward_sum / (int64_t)total;
    }
}

int64_t met_balance_bp(int64_t threat_sum, int64_t reward_sum) {
    int64_t total = threat_sum + reward_sum;
    if (total == 0) {
        return 0;
    }
    return threat_sum * 10000 / total;
}

int64_t met_risky(const Dungeon *dungeon, int64_t threshold) {
    RoomRef hits[MAX_ROOMS];
    return (int64_t)srch_filter(dungeon, threshold, MAX_REWARD, hits, MAX_ROOMS);
}

int64_t met_mean(const int64_t *values, int count) {
    int index = 0;
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (; index < count; index += 1) {
        total += values[index];
    }
    return total / (int64_t)count;
}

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

int64_t met_median(int64_t *values, int count) {
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_cmp);
    mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void met_fmt_state(const Dungeon *dungeon, char *buf, size_t cap) {
    snprintf(buf, cap, "STATE %s depth=%d gold=%" PRId64 " runs=%" PRId64
                      " score=%" PRId64 " cleared=%" PRId64 " filled=%" PRId64,
             dungeon->ident, dungeon->depth, dungeon->gold, dungeon->runs,
             dungeon->last_score, dungeon->total_cleared,
             dom_filled_count(dungeon));
}

void met_fmt_stats(int64_t dungeons, int64_t runs, int64_t cleared, const char *best,
                   int64_t best_score, int64_t mean, int64_t median, char *buf,
                   size_t cap) {
    snprintf(buf, cap,
             "STATS dungeons=%" PRId64 " runs=%" PRId64 " cleared=%" PRId64
             " best=%s best_score=%" PRId64 " mean=%" PRId64 " median=%" PRId64,
             dungeons, runs, cleared, best, best_score, mean, median);
}
