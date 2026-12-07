#include "common.h"

void lb_init(LineBuf *buf) {
    memset(buf, 0, sizeof(*buf));
}

bool lb_push(LineBuf *buf, const char *text) {
    if (buf->count >= buf->cap) {
        int cap = buf->cap == 0 ? 16 : buf->cap * 2;
        char **grown = (char **)realloc(buf->items, sizeof(char *) * (size_t)cap);
        if (grown == NULL) {
            return false;
        }
        buf->items = grown;
        buf->cap = cap;
    }
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, text, len + 1);
    buf->items[buf->count] = copy;
    buf->count += 1;
    return true;
}

void lb_free(LineBuf *buf) {
    for (int i = 0; i < buf->count; ++i) {
        free(buf->items[i]);
    }
    free(buf->items);
    buf->items = NULL;
    buf->count = 0;
    buf->cap = 0;
}

static int value_compare(const void *left_ptr, const void *right_ptr) {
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

int64_t met_median(const int64_t *values, int n) {
    if (n <= 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, int n, int percent) {
    if (n <= 0) {
        return 0;
    }
    int index = ((n - 1) * percent) / 100;
    return values[index];
}

void met_peak(const Clip *clip, int64_t *peak, int64_t *peak_bps) {
    *peak = -1;
    *peak_bps = 0;
    for (int i = 0; i < clip->mark_count; ++i) {
        int64_t bps = clip->marks[i].bps;
        if (*peak < 0 || bps > *peak_bps) {
            *peak = clip->marks[i].frame;
            *peak_bps = bps;
        }
    }
}

ReportStats met_report(const Clip *clip) {
    ReportStats stats;
    memset(&stats, 0, sizeof(stats));
    int n = clip->mark_count;
    int64_t *values = NULL;
    if (n > 0) {
        values = (int64_t *)malloc(sizeof(int64_t) * (size_t)n);
    }
    for (int i = 0; i < n; ++i) {
        if (values != NULL) {
            values[i] = clip->marks[i].bps;
        }
        stats.sum += clip->marks[i].bps;
    }
    if (values != NULL) {
        qsort(values, (size_t)n, sizeof(int64_t), value_compare);
    }
    stats.marks = (int64_t)n;
    stats.mean = n > 0 ? stats.sum / (int64_t)n : 0;
    stats.median = met_median(values, n);
    stats.p90 = met_percentile(values, n, 90);
    met_peak(clip, &stats.peak, &stats.peak_bps);
    stats.coverage = ((int64_t)n * 10000) / clip->frames;
    free(values);
    return stats;
}

bool met_report_line(const Clip *clip, LineBuf *out) {
    ReportStats stats = met_report(clip);
    char line[320];
    snprintf(line, sizeof(line),
             "OK REPORT %s marks=%" PRId64 " sum=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " peak=%" PRId64 " peak_bps=%" PRId64
             " coverage=%" PRId64,
             clip->id, stats.marks, stats.sum, stats.mean, stats.median, stats.p90,
             stats.peak, stats.peak_bps, stats.coverage);
    return lb_push(out, line);
}

bool met_frame_lines(const char *clip_id, const SampleList *rows, LineBuf *out) {
    char line[320];
    snprintf(line, sizeof(line), "OK FILTER %s count=%d", clip_id, rows->count);
    if (!lb_push(out, line)) {
        return false;
    }
    for (int i = 0; i < rows->count; ++i) {
        snprintf(line, sizeof(line), "FRAME %" PRId64 " %" PRId64, rows->items[i].frame,
                 rows->items[i].bps);
        if (!lb_push(out, line)) {
            return false;
        }
    }
    return true;
}
