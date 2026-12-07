#include "common.h"

void lb_init(LineBuf *buf) {
    buf->items = NULL;
    buf->count = 0;
    buf->cap = 0;
}

void lb_push(LineBuf *buf, const char *text) {
    if (buf->count >= buf->cap) {
        int next = buf->cap == 0 ? 8 : buf->cap * 2;
        char **grown = (char **)realloc(buf->items, (size_t)next * sizeof(char *));
        if (grown == NULL) {
            return;
        }
        buf->items = grown;
        buf->cap = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, text, length + 1);
    buf->items[buf->count] = copy;
    buf->count += 1;
}

void lb_free(LineBuf *buf) {
    for (int i = 0; i < buf->count; ++i) {
        free(buf->items[i]);
    }
    free(buf->items);
    lb_init(buf);
}

const char *met_render_error(const char *code, const char *detail) {
    static char line[192];
    if (detail == NULL || detail[0] == '\0') {
        (void)snprintf(line, sizeof(line), "ERR %s", code);
    } else {
        (void)snprintf(line, sizeof(line), "ERR %s %s", code, detail);
    }
    return line;
}

static int cmp_duration(const void *left, const void *right) {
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

Stats met_aggregate(const Task *tasks, int count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = count;
    int64_t *durations = NULL;
    if (count > 0) {
        durations = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    }
    for (int i = 0; i < count; ++i) {
        stats.total += tasks[i].dur;
        if (tasks[i].due == 0) {
            stats.overdue += 1;
        }
        if (durations != NULL) {
            durations[i] = tasks[i].dur;
        }
    }
    if (count == 0 || durations == NULL) {
        free(durations);
        return stats;
    }
    qsort(durations, (size_t)count, sizeof(int64_t), cmp_duration);
    stats.mean = stats.total / count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats.median = durations[middle];
    } else {
        stats.median = (durations[middle - 1] + durations[middle]) / 2;
    }
    int64_t index = (9 * (int64_t)count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    stats.p90 = durations[index];
    dom_count_bands(tasks, count, stats.bands);
    free(durations);
    return stats;
}

void met_report(const Task *tasks, int count, LineBuf *out) {
    Stats stats = met_aggregate(tasks, count);
    char line[256];
    (void)snprintf(line, sizeof(line),
                   "REPORT count=%d total=%" PRId64 " mean=%" PRId64
                   " median=%" PRId64 " p90=%" PRId64 " overdue=%" PRId64
                   " bands=%" PRId64 "/%" PRId64 "/%" PRId64 "/%" PRId64,
                   stats.count, stats.total, stats.mean, stats.median, stats.p90,
                   stats.overdue, stats.bands[0], stats.bands[1], stats.bands[2],
                   stats.bands[3]);
    lb_push(out, line);
    Task leaders[3];
    int top = srch_top_k(tasks, count, 3, leaders);
    for (int i = 0; i < top; ++i) {
        (void)snprintf(line, sizeof(line), "TOP %s score=%" PRId64, leaders[i].tid,
                       dom_score(&leaders[i]));
        lb_push(out, line);
    }
    (void)snprintf(line, sizeof(line), "END count=%d", count);
    lb_push(out, line);
}
