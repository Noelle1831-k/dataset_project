#include "app.h"

typedef struct {
    int dur;
    char id[MAX_ID];
} MedianRow;

int lower_median(const Clip *clips, int count) {
    MedianRow rows[MAX_CLIPS];
    int idx = 0;
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        rows[i].dur = clips[i].dur;
        snprintf(rows[i].id, MAX_ID, "%s", clips[i].id);
    }
    for (int i = 1; i < count; i += 1) {
        MedianRow key = rows[i];
        int j = i - 1;
        while (j >= 0) {
            int before = 0;
            if (rows[j].dur != key.dur) {
                before = rows[j].dur < key.dur;
            } else {
                before = strcmp(rows[j].id, key.id) < 0;
            }
            if (before) {
                break;
            }
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    idx = (count - 1) / 2;
    return rows[idx].dur;
}

void cmd_stats(const Store *st, char *out) {
    long long total = 0;
    int mean = 0;
    int live = st->count;
    for (int i = 0; i < live; i += 1) {
        total += st->clips[i].dur;
    }
    if (live > 0) {
        mean = (int)(total / live);
    }
    int p50 = lower_median(st->clips, live);
    int overlap = total_overlap(st);
    char top[MAX_ID];
    best_cost_id(st, top, MAX_ID);
    snprintf(out, OUT_SIZE, "OK %d %lld %d %d %d %s", live, total, mean, p50, overlap, top);
}

int format_report(const Store *st, char *out, int cap) {
    long long total = 0;
    int live = st->count;
    int used = 0;
    for (int i = 0; i < live; i += 1) {
        total += st->clips[i].dur;
    }
    if (live == 0) {
        total = 0;
    }
    char top[MAX_ID];
    best_cost_id(st, top, MAX_ID);
    used = snprintf(out, (size_t)cap, "live=%d\ntotal=%lld\nmean=%lld\np50=%d\noverlap=%d\ntop=%s",
                    live, total, live > 0 ? total / live : 0LL,
                    lower_median(st->clips, live), total_overlap(st), top);
    return used;
}
