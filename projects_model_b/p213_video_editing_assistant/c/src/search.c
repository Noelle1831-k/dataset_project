#include "common.h"

static int cmp_id(const char *left, const char *right) {
    const int result = strcmp(left, right);
    return result < 0 ? -1 : (result > 0 ? 1 : 0);
}

static int64_t metric_value(const Clip *clip, const char *key) {
    if (strcmp(key, "duration") == 0) return clip->dur;
    if (strcmp(key, "quality") == 0) return clip->quality;
    return clip->score;
}

static int cmp_clip(const Clip *left, const Clip *right, const char *key,
                    bool descending) {
    if (strcmp(key, "id") == 0) {
        const int order = cmp_id(left->id, right->id);
        return descending ? -order : order;
    }
    const int64_t lv = metric_value(left, key);
    const int64_t rv = metric_value(right, key);
    if (lv != rv) {
        return descending ? (lv > rv ? -1 : 1) : (lv < rv ? -1 : 1);
    }
    return cmp_id(left->id, right->id);
}

static void order_clips(Clip *items, int n, const char *key, bool descending) {
    for (int i = 1; i < n; ++i) {
        Clip hold = items[i];
        int j = i;
        while (j > 0) {
            const int cmp = cmp_clip(&items[j - 1], &hold, key, descending);
            if (cmp <= 0) break;
            items[j] = items[j - 1];
            --j;
        }
        items[j] = hold;
    }
}

void srch_row(const Clip *clip, char *out, size_t cap) {
    snprintf(out, cap,
             "ROW id=%s dur=%" PRId64 " quality=%" PRId64 " motion=%" PRId64
             " tilt=%" PRId64 " score=%" PRId64 " action=%s",
             clip->id, clip->dur, clip->quality, clip->motion, clip->tilt,
             clip->score, clip->action);
}

int srch_filter(const Registry *reg, const FilterOptions *options,
                char (*lines)[LINE_CAP], int cap) {
    Clip selected[MAX_CLIPS];
    int count = 0;
    for (int i = 0; i < reg->n; ++i) {
        const Clip *clip = &reg->items[i];
        if (clip->quality < options->qmin || clip->quality > options->qmax) continue;
        if (clip->dur > options->dmax) continue;
        if (options->action[0] != '\0' && strcmp(clip->action, options->action) != 0) continue;
        selected[count++] = *clip;
    }
    order_clips(selected, count, options->sort_key, options->descending);
    int shown = count;
    if ((int64_t)shown > options->limit) shown = (int)options->limit;
    if (cap < 1) return 0;
    snprintf(lines[0], LINE_CAP, "COUNT %d", shown);
    for (int i = 0; i < shown && i + 1 < cap; ++i) {
        srch_row(&selected[i], lines[i + 1], LINE_CAP);
    }
    return shown + 1;
}

int srch_leaderboard(const Registry *reg, int64_t limit, const char *metric,
                     bool descending, char (*lines)[LINE_CAP], int cap) {
    Clip ordered[MAX_CLIPS];
    memcpy(ordered, reg->items, (size_t)reg->n * sizeof(Clip));
    const char *key = strcmp(metric, "duration") == 0 ? "duration" : metric;
    order_clips(ordered, reg->n, key, descending);
    int shown = reg->n;
    if ((int64_t)shown > limit) shown = (int)limit;
    for (int i = 0; i < shown && i < cap; ++i) {
        const int64_t value = metric_value(&ordered[i], key);
        snprintf(lines[i], LINE_CAP, "RANK rank=%d id=%s value=%" PRId64,
                 i + 1, ordered[i].id, value);
    }
    return shown;
}
