#include "common.h"

static int int_cmp(const void *lhs, const void *rhs) {
    const int left = *(const int *)lhs;
    const int right = *(const int *)rhs;
    return (left > right) - (left < right);
}

int64_t met_percentile(const int *ordered, int count) {
    int index = (95 * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index > count - 1) index = count - 1;
    return (int64_t)ordered[index] * 100;
}

static void add_hit(char (*hits)[NAME_WIDTH + 1], int *count,
                    const char *name) {
    for (int index = 0; index < *count; ++index) {
        if (strcmp(hits[index], name) == 0) return;
    }
    if (*count >= MAX_FILES) return;
    snprintf(hits[*count], NAME_WIDTH + 1, "%s", name);
    *count += 1;
}

void met_summarize(const Registry *reg, const DomScan *scan,
                   char *out, size_t cap) {
    int lengths[MAX_BLOCK_RECORDS];
    const int count = scan->count;
    int64_t dup = 0;
    for (int index = 0; index < count; ++index) {
        lengths[index] = scan->items[index].length;
        dup += (int64_t)lengths[index];
    }
    const int64_t total = reg_total_tokens(reg);
    int64_t rate = total > 0 ? dup * 10000 / total : 0;
    if (rate > 10000) rate = 10000;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p95 = 0;
    int64_t maxlen = 0;
    if (count > 0) {
        qsort(lengths, (size_t)count, sizeof(lengths[0]), int_cmp);
        mean = dup * 100 / count;
        if (count % 2 == 1) {
            median = (int64_t)lengths[count / 2] * 100;
        } else {
            median = ((int64_t)lengths[count / 2 - 1] +
                      (int64_t)lengths[count / 2]) * 100 / 2;
        }
        p95 = met_percentile(lengths, count);
        maxlen = (int64_t)lengths[count - 1];
    }
    char hits[MAX_FILES][NAME_WIDTH + 1];
    int nhits = 0;
    for (int index = 0; index < count; ++index) {
        add_hit(hits, &nhits, scan->items[index].a_name);
        add_hit(hits, &nhits, scan->items[index].b_name);
    }
    snprintf(out, cap,
             "OK METRICS files=%d tokens=%" PRId64 " blocks=%d dup_tokens=%"
             PRId64 " rate=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p95=%" PRId64 " maxlen=%" PRId64 " files_hit=%d",
             reg_size(reg), total, count, dup, rate, mean, median, p95,
             maxlen, nhits);
}
