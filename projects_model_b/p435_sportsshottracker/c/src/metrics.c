#include "common.h"

static void met_copy(char *dest, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dest, src, len);
    dest[len] = '\0';
}

static int met_cmp_i64(const void *left, const void *right) {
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

int64_t met_lower_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

int64_t met_nearest_rank(const int64_t *values, int count, int percent) {
    int64_t index;
    if (count <= 0) {
        return 0;
    }
    index = ((int64_t)count - 1) * percent / 100;
    return values[(int)index];
}

void met_hot_zone(const Shot *shots, int count, char *out, size_t cap) {
    int64_t counts[ZONE_COUNT] = {0, 0, 0, 0, 0};
    int idx;
    int best = 0;
    for (idx = 0; idx < count; idx++) {
        if (dom_is_made(&shots[idx])) {
            counts[dom_zone_index(shots[idx].dist)]++;
        }
    }
    for (idx = 1; idx < ZONE_COUNT; idx++) {
        if (counts[idx] > counts[best]) {
            best = idx;
        }
    }
    if (counts[best] == 0) {
        met_copy(out, cap, "none");
        return;
    }
    met_copy(out, cap, ZONES[best]);
}

void met_summarize(const Shot *shots, int count, Summary *out) {
    int64_t distances[MAX_SHOTS];
    int64_t total_dist = 0;
    int idx;
    out->attempts = count;
    out->made = 0;
    out->missed = 0;
    out->acc_bps = 0;
    out->avg = 0;
    out->median = 0;
    out->p90 = 0;
    met_copy(out->hot, ZONE_CAP, "none");
    for (idx = 0; idx < count; idx++) {
        distances[idx] = shots[idx].dist;
        total_dist += shots[idx].dist;
        if (dom_is_made(&shots[idx])) {
            out->made++;
        }
    }
    out->missed = out->attempts - out->made;
    if (out->attempts > 0) {
        out->acc_bps = out->made * 10000 / out->attempts;
        out->avg = total_dist / out->attempts;
    }
    qsort(distances, (size_t)count, sizeof(int64_t), met_cmp_i64);
    out->median = met_lower_median(distances, count);
    out->p90 = met_nearest_rank(distances, count, 90);
    met_hot_zone(shots, count, out->hot, ZONE_CAP);
}

void met_format_report(const Athlete *athlete, const Summary *stats, const char *alert,
                       char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT athlete=%s sport=%s attempts=%" PRId64 " made=%" PRId64
             " missed=%" PRId64 " acc_bps=%" PRId64 " avg=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " hot=%s alert=%s",
             athlete->id, athlete->sport, stats->attempts, stats->made,
             stats->missed, stats->acc_bps, stats->avg, stats->median,
             stats->p90, stats->hot, alert);
}

int met_format_leaderboard(const char *metric, const Entry *entries, int count,
                           char (*lines)[LINE_CAP], int cap) {
    int idx;
    int used = 0;
    if (used >= cap) {
        return 0;
    }
    snprintf(lines[used], LINE_CAP, "LEADERBOARD metric=%s entries=%d", metric, count);
    used++;
    for (idx = 0; idx < count && used < cap; idx++) {
        snprintf(lines[used], LINE_CAP,
                 "RANK %" PRId64 " id=%s name=%s sport=%s attempts=%" PRId64
                 " made=%" PRId64 " acc_bps=%" PRId64,
                 entries[idx].rank, entries[idx].athlete_id, entries[idx].name,
                 entries[idx].sport, entries[idx].attempts, entries[idx].made,
                 entries[idx].acc_bps);
        used++;
    }
    return used;
}

void met_format_update(const UpdateResult *payload, char *out, size_t cap) {
    snprintf(out, cap, "OK UPDATE shot=%" PRId64 " dist=%" PRId64 " outcome=%s",
             payload->shot, payload->dist, payload->outcome);
}
