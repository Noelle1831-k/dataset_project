#include "common.h"

static bool reply_grow(Reply *reply) {
    size_t next = reply->capacity == 0 ? 8 : reply->capacity * 2;
    char **grown = (char **)realloc(reply->items, next * sizeof(char *));
    if (grown == NULL) {
        return false;
    }
    reply->items = grown;
    reply->capacity = next;
    return true;
}

void reply_init(Reply *reply) {
    reply->items = NULL;
    reply->count = 0;
    reply->capacity = 0;
}

void reply_add(Reply *reply, const char *text) {
    reply_addf(reply, "%s", text);
}

void reply_addf(Reply *reply, const char *format, ...) {
    va_list args;
    va_list probe;
    va_start(args, format);
    va_copy(probe, args);
    int needed = vsnprintf(NULL, 0, format, probe);
    va_end(probe);
    if (needed < 0) {
        va_end(args);
        return;
    }
    char *buffer = (char *)malloc((size_t)needed + 1);
    if (buffer == NULL) {
        va_end(args);
        return;
    }
    vsnprintf(buffer, (size_t)needed + 1, format, args);
    va_end(args);
    if (reply->count == reply->capacity && !reply_grow(reply)) {
        free(buffer);
        return;
    }
    reply->items[reply->count] = buffer;
    reply->count += 1;
}

void reply_free(Reply *reply) {
    for (size_t index = 0; index < reply->count; index += 1) {
        free(reply->items[index]);
    }
    free(reply->items);
    reply->items = NULL;
    reply->count = 0;
    reply->capacity = 0;
}

static int cmp_metric(const void *left, const void *right) {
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

Stats met_compute(const DomDataset *dataset) {
    size_t count = dataset->count;
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        return stats;
    }
    memcpy(values, dataset->values, count * sizeof(int64_t));
    qsort(values, count, sizeof(int64_t), cmp_metric);
    long long total = 0;
    long long distinct = 0;
    long long best = 0;
    long long run = 0;
    int64_t mode = values[0];
    for (size_t index = 0; index < count; index += 1) {
        total += values[index];
        if (index > 0 && values[index] == values[index - 1]) {
            run += 1;
        } else {
            run = 1;
            distinct += 1;
        }
        if (run > best) {
            best = run;
            mode = values[index];
        }
    }
    stats.n = (long long)count;
    stats.distinct = distinct;
    stats.sum = total;
    stats.mean100 = (long long)dom_trunc_div(total * 100, (int64_t)count);
    if (count % 2 == 1) {
        stats.median100 = (long long)(values[count / 2] * 100);
    } else {
        int64_t pair = values[count / 2 - 1] + values[count / 2];
        stats.median100 = (long long)dom_trunc_div(pair * 100, 2);
    }
    stats.mode = (long long)mode;
    int64_t smallest = 0;
    int64_t largest = 0;
    srch_extremes(dataset, &smallest, &largest);
    stats.min = (long long)smallest;
    stats.max = (long long)largest;
    free(values);
    return stats;
}

void met_render_register(Reply *reply, const char *ds_id, const char *label) {
    reply_addf(reply, "OK REGISTER ds=%s label=%s", ds_id, label);
}

void met_render_add(Reply *reply, const char *ds_id, int64_t value, size_t total) {
    reply_addf(reply, "OK ADD ds=%s value=%lld n=%llu", ds_id, (long long)value,
               (unsigned long long)total);
}

void met_render_freq(Reply *reply, const DomDataset *dataset, const Row *rows,
                     size_t row_count) {
    reply_addf(reply, "FREQ ds=%s rows=%llu", dataset->ds_id,
               (unsigned long long)row_count);
    for (size_t index = 0; index < row_count; index += 1) {
        reply_addf(reply, "ROW value=%lld count=%lld", (long long)rows[index].value,
                   (long long)rows[index].count);
    }
}

void met_render_leaderboard(Reply *reply, const DomDataset *dataset,
                            const Row *rows, size_t row_count, size_t limit) {
    reply_addf(reply, "LEADERBOARD ds=%s k=%llu", dataset->ds_id,
               (unsigned long long)limit);
    for (size_t index = 0; index < row_count; index += 1) {
        long long share = (long long)dom_trunc_div(
            rows[index].count * 10000, (int64_t)dataset->count);
        reply_addf(reply, "RANK rank=%llu value=%lld count=%lld share10000=%lld",
                   (unsigned long long)(index + 1), (long long)rows[index].value,
                   (long long)rows[index].count, share);
    }
}

void met_render_stats(Reply *reply, const DomDataset *dataset, const Stats *stats) {
    reply_addf(reply,
               "STATS ds=%s n=%lld distinct=%lld sum=%lld mean100=%lld "
               "median100=%lld mode=%lld min=%lld max=%lld",
               dataset->ds_id, stats->n, stats->distinct, stats->sum,
               stats->mean100, stats->median100, stats->mode, stats->min,
               stats->max);
}

void met_render_filter(Reply *reply, const DomDataset *dataset, int64_t low,
                       int64_t high, const Scan *scan) {
    long long ratio = (long long)dom_trunc_div(scan->inside * 10000,
                                               (int64_t)dataset->count);
    reply_addf(reply,
               "FILTER ds=%s lo=%lld hi=%lld in=%lld below=%lld above=%lld "
               "ratio10000=%lld",
               dataset->ds_id, (long long)low, (long long)high, scan->inside,
               scan->below, scan->above, ratio);
}

void met_render_inspect(Reply *reply, const DomDataset *dataset,
                        long long revision, size_t depth, const char *last_op) {
    reply_addf(reply,
               "INSPECT ds=%s label=%s n=%llu distinct=%llu created=%lld "
               "version=%lld journal=%llu last=%s",
               dataset->ds_id, dataset->label,
               (unsigned long long)dataset->count,
               (unsigned long long)dom_distinct(dataset), dataset->created,
               revision, (unsigned long long)depth, last_op);
}

void met_render_rollback(Reply *reply, size_t undone, long long revision) {
    reply_addf(reply, "ROLLBACK undone=%llu version=%lld",
               (unsigned long long)undone, revision);
}
