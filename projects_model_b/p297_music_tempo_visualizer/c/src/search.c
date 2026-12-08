#include "common.h"

typedef struct {
    Track *track;
    int64_t mean;
    int64_t peak;
    int64_t variance;
} Summary;

typedef struct {
    int64_t value;
    Track *track;
} RankRow;

static int cmp_summary(const void *left, const void *right) {
    const Summary *a = (const Summary *)left;
    const Summary *b = (const Summary *)right;
    if (a->mean != b->mean) {
        return a->mean > b->mean ? -1 : 1;
    }
    return strcmp(a->track->id, b->track->id);
}

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->track->id, b->track->id);
}

static Summary summarize(Track *track) {
    Stats stats;
    Summary summary;
    met_compute(track, &stats);
    summary.track = track;
    summary.mean = stats.mean_x100;
    summary.peak = stats.peak;
    summary.variance = stats.variance_x100;
    return summary;
}

void srch_filter(Registry *reg, int64_t minimum, int64_t maximum, const char *style,
                 char *output, size_t cap) {
    Summary picked[MAX_TRACKS];
    int count = 0;
    int index = 0;
    size_t used = 0;
    for (index = 0; index < reg->len; ++index) {
        Summary item = summarize(&reg->items[index]);
        if (item.mean < minimum * 100 || item.mean > maximum * 100) {
            continue;
        }
        if (style != NULL && strcmp(item.track->style, style) != 0) {
            continue;
        }
        picked[count] = item;
        count += 1;
    }
    qsort(picked, (size_t)count, sizeof(Summary), cmp_summary);
    used = (size_t)snprintf(output, cap, "FILTER count=%d", count);
    for (index = 0; index < count && used < cap; ++index) {
        int written = snprintf(output + used, cap - used,
                               "\nTRACK id=%s mean_x100=%" PRId64 " style=%s bars=%d",
                               picked[index].track->id, picked[index].mean,
                               picked[index].track->style, picked[index].track->bars);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
}

void srch_leaderboard(Registry *reg, const char *metric, int64_t limit,
                      char *output, size_t cap) {
    RankRow rows[MAX_TRACKS];
    int count = reg->len;
    int visible = 0;
    int index = 0;
    size_t used = 0;
    for (index = 0; index < count; ++index) {
        Summary item = summarize(&reg->items[index]);
        int64_t value = item.mean;
        if (strcmp(metric, "peak") == 0) {
            value = item.peak;
        } else if (strcmp(metric, "variance") == 0) {
            value = item.variance;
        }
        rows[index].value = value;
        rows[index].track = item.track;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), cmp_rank);
    visible = count;
    if ((int64_t)visible > limit) {
        visible = (int)limit;
    }
    used = (size_t)snprintf(output, cap, "LEADERBOARD metric=%s count=%d", metric, visible);
    for (index = 0; index < visible && used < cap; ++index) {
        int written = snprintf(output + used, cap - used,
                               "\nRANK pos=%d id=%s value=%" PRId64,
                               index + 1, rows[index].track->id, rows[index].value);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
}
