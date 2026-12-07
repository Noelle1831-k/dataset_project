#include "common.h"

static int compare_values(const void *left_raw, const void *right_raw) {
    int64_t left = *(const int64_t *)left_raw;
    int64_t right = *(const int64_t *)right_raw;
    return left < right ? -1 : (left > right ? 1 : 0);
}

static size_t append(char *out, size_t cap, size_t used, const char *line) {
    if (used >= cap) {
        return used;
    }
    int written = snprintf(out + used, cap - used, "%s\n", line);
    if (written < 0) {
        return used;
    }
    size_t size = (size_t)written;
    return used + (size < cap - used ? size : cap - used - 1);
}

void met_stats(const int64_t *values, int count, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    stats->count = count;
    if (count == 0) {
        return;
    }
    int64_t sorted[MAX_DOCS];
    for (int index = 0; index < count; index++) {
        sorted[index] = values[index];
    }
    qsort(sorted, (size_t)count, sizeof(int64_t), compare_values);
    for (int index = 0; index < count; index++) {
        stats->total += sorted[index];
    }
    stats->mean = stats->total / stats->count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats->median = sorted[middle];
    } else {
        stats->median = (sorted[middle - 1] + sorted[middle]) / 2;
    }
    int p90 = ((count - 1) * 90) / 100;
    stats->p90 = sorted[p90];
    stats->max = sorted[count - 1];
}

void met_document(const Document *doc, char *out, size_t out_size) {
    snprintf(out, out_size,
             "DOC id=%s category=%s amount=%" PRId64 " retention=%" PRId64
             " security=%" PRId64 " version=%" PRId64,
             doc->id, doc->category, doc->amount, doc->retention,
             doc->security, doc->version);
}

void met_row(const Document *doc, char *out, size_t out_size) {
    snprintf(out, out_size,
             "ROW id=%s category=%s amount=%" PRId64 " retention=%" PRId64
             " security=%" PRId64 " version=%" PRId64,
             doc->id, doc->category, doc->amount, doc->retention,
             doc->security, doc->version);
}

void met_report(int64_t day, const Document *docs, int count, int top_k,
                char *out, size_t out_size) {
    int active = 0, due = 0, expired = 0;
    int64_t live[MAX_DOCS];
    int live_count = 0;
    for (int index = 0; index < count; index++) {
        DocState state = dom_state(&docs[index], day);
        if (state == DOC_EXPIRED) {
            expired += 1;
        } else {
            live[live_count++] = docs[index].amount;
            if (state == DOC_DUE) {
                due += 1;
            } else {
                active += 1;
            }
        }
    }
    size_t used = 0;
    char line[128];
    snprintf(line, sizeof(line),
             "REPORT day=%" PRId64 " total=%d active=%d due=%d expired=%d",
             day, count, active, due, expired);
    used = append(out, out_size, used, line);
    CategoryTotal ranking[MAX_CATEGORIES];
    int groups = srch_top(docs, count, day, top_k, ranking, MAX_CATEGORIES);
    for (int index = 0; index < groups; index++) {
        snprintf(line, sizeof(line),
                 "CATEGORY rank=%d name=%s count=%" PRId64 " amount=%" PRId64,
                 index + 1, ranking[index].name, ranking[index].count,
                 ranking[index].amount);
        used = append(out, out_size, used, line);
    }
    Stats stats;
    met_stats(live, live_count, &stats);
    snprintf(line, sizeof(line),
             "STAT count=%" PRId64 " total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64,
             stats.count, stats.total, stats.mean, stats.median,
             stats.p90, stats.max);
    append(out, out_size, used, line);
}
