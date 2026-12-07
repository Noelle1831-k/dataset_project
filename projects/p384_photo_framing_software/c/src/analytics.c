#include "app.h"

static long long total_area(const Store *st) {
    long long total = 0;
    for (int i = 0; i < st->count; i += 1) {
        total += (long long)frame_area(&st->frames[i]);
    }
    return total;
}

static long long mean_area(long long total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / (long long)count;
}

static int median_area(const Store *st) {
    Frame *ordered = NULL;
    int pick = 0;
    int value = 0;
    if (st->count == 0) {
        return 0;
    }
    ordered = (Frame *)malloc(sizeof(Frame) * (size_t)st->count);
    if (ordered == NULL) {
        return 0;
    }
    sort_frames(st->frames, st->count, "area", ordered);
    pick = (st->count - 1) / 2;
    value = frame_area(&ordered[pick]);
    free(ordered);
    return value;
}

static int max_border(const Store *st) {
    int best = 0;
    for (int i = 0; i < st->count; i += 1) {
        if (st->frames[i].border > best) {
            best = st->frames[i].border;
        }
    }
    return best;
}

static int covered_bp(const Store *st) {
    long long cap = (long long)capacity(st);
    long long bp = 0;
    if (cap <= 0) {
        return 0;
    }
    bp = (total_area(st) * 10000LL) / cap;
    if (bp > 10000LL) {
        return 10000;
    }
    return (int)bp;
}

static void style_breakdown(const Store *st, char *out, int cap) {
    static const char *const styles[] = {"artistic", "classic", "modern"};
    int used = 0;
    int emitted = 0;
    if (st->count == 0) {
        strncpy(out, "-", (size_t)cap);
        return;
    }
    out[0] = '\0';
    for (int s = 0; s < 3; s += 1) {
        int seen = 0;
        for (int i = 0; i < st->count; i += 1) {
            if (strcmp(st->frames[i].style, styles[s]) == 0) {
                seen += 1;
            }
        }
        if (seen > 0) {
            if (emitted > 0) {
                used += snprintf(out + used, (size_t)(cap - used), ",");
            }
            used += snprintf(out + used, (size_t)(cap - used), "%s:%d", styles[s], seen);
            emitted += 1;
        }
    }
}

int cmd_stats(Store *st, char *out) {
    char styles[128];
    long long total = 0;
    long long mean = 0;
    int median = 0;
    int border = 0;
    int bp = 0;
    if (!st->has_canvas) {
        strcpy(out, "ERR NO_CANVAS");
        return 0;
    }
    total = total_area(st);
    mean = mean_area(total, st->count);
    median = median_area(st);
    border = max_border(st);
    bp = covered_bp(st);
    style_breakdown(st, styles, 128);
    snprintf(out, 512, "OK STATS %d %lld %d %lld %d %d %s",
             st->count, total, bp, mean, median, border, styles);
    return 1;
}
