#include "common.h"

void sample_list_init(SampleList *list) {
    memset(list, 0, sizeof(*list));
}

void sample_list_free(SampleList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->cap = 0;
}

bool sample_list_push(SampleList *list, int64_t frame, int64_t bps) {
    if (list->count >= list->cap) {
        int cap = list->cap == 0 ? 8 : list->cap * 2;
        Sample *grown = (Sample *)realloc(list->items, sizeof(Sample) * (size_t)cap);
        if (grown == NULL) {
            return false;
        }
        list->items = grown;
        list->cap = cap;
    }
    list->items[list->count].frame = frame;
    list->items[list->count].bps = bps;
    list->count += 1;
    return true;
}

void srch_scan(const Clip *clip, int64_t start, int64_t end, SampleList *out) {
    sample_list_init(out);
    for (int i = 0; i < clip->mark_count; ++i) {
        int64_t frame = clip->marks[i].frame;
        if (frame < start) {
            continue;
        }
        if (frame > end) {
            break;
        }
        if (!sample_list_push(out, frame, clip->marks[i].bps)) {
            return;
        }
    }
}

bool srch_filter(const Clip *clip, int64_t min_bps, int64_t start, int64_t end, SampleList *out) {
    sample_list_init(out);
    for (int i = 0; i < clip->mark_count; ++i) {
        int64_t frame = clip->marks[i].frame;
        if (frame < start) {
            continue;
        }
        if (frame > end) {
            break;
        }
        if (clip->marks[i].bps < min_bps) {
            continue;
        }
        if (!sample_list_push(out, frame, clip->marks[i].bps)) {
            return false;
        }
    }
    return true;
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const Sample *left = (const Sample *)left_ptr;
    const Sample *right = (const Sample *)right_ptr;
    if (left->bps != right->bps) {
        return left->bps > right->bps ? -1 : 1;
    }
    if (left->frame != right->frame) {
        return left->frame < right->frame ? -1 : 1;
    }
    return 0;
}

bool srch_leaderboard(const Clip *clip, int64_t k, SampleList *out) {
    if (!srch_filter(clip, 0, 0, clip->frames - 1, out)) {
        return false;
    }
    qsort(out->items, (size_t)out->count, sizeof(Sample), rank_compare);
    if ((int64_t)out->count > k) {
        out->count = (int)k;
    }
    return true;
}

TrackStats srch_track(const Clip *clip, int64_t start, int64_t end) {
    TrackStats stats;
    memset(&stats, 0, sizeof(stats));
    stats.peak = -1;
    int64_t total = 0;
    int64_t first = -1;
    int64_t last = -1;
    for (int i = 0; i < clip->mark_count; ++i) {
        int64_t frame = clip->marks[i].frame;
        if (frame < start) {
            continue;
        }
        if (frame > end) {
            break;
        }
        int64_t bps = clip->marks[i].bps;
        if (first < 0) {
            first = frame;
        }
        last = frame;
        stats.count += 1;
        total += bps;
        if (stats.peak < 0 || bps > stats.peak_bps) {
            stats.peak = frame;
            stats.peak_bps = bps;
        }
    }
    if (stats.count > 0) {
        stats.mean = total / stats.count;
    }
    if (stats.count >= 2) {
        stats.span = last - first;
    }
    return stats;
}

bool srch_rank_lines(const Clip *clip, int64_t k, LineBuf *out) {
    SampleList rows;
    if (!srch_leaderboard(clip, k, &rows)) {
        sample_list_free(&rows);
        return false;
    }
    char line[256];
    snprintf(line, sizeof(line), "OK LEADERBOARD %s count=%d", clip->id, rows.count);
    if (!lb_push(out, line)) {
        sample_list_free(&rows);
        return false;
    }
    for (int i = 0; i < rows.count; ++i) {
        snprintf(line, sizeof(line), "RANK %d frame=%" PRId64 " bps=%" PRId64, i + 1,
                 rows.items[i].frame, rows.items[i].bps);
        if (!lb_push(out, line)) {
            sample_list_free(&rows);
            return false;
        }
    }
    sample_list_free(&rows);
    return true;
}
