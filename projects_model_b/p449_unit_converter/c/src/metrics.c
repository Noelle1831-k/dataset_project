#include "common.h"

void out_reset(OutBuf *out)
{
    out->count = 0;
}

void out_push(OutBuf *out, const char *line)
{
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(out->items[out->count], MAX_OUT_LEN, "%s", line);
    ++out->count;
}

static int compare_uses(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_stats(const Record *records, size_t count, char *line, size_t size)
{
    int64_t total_uses = 0;
    int64_t factor_sum = 0;
    int64_t uses[MAX_RECORDS];
    for (size_t index = 0; index < count; ++index) {
        total_uses += records[index].uses;
        factor_sum += records[index].factor;
        uses[index] = records[index].uses;
    }
    qsort(uses, count, sizeof(int64_t), compare_uses);
    int64_t mean_factor = count == 0 ? 0 : factor_sum / (int64_t)count;
    int64_t median_uses = count == 0 ? 0 : uses[(count - 1) / 2];
    int64_t max_uses = count == 0 ? 0 : uses[count - 1];
    snprintf(line, size,
             "STATS count=%" PRId64 " total_uses=%" PRId64
             " mean_factor=%" PRId64 " median_uses=%" PRId64
             " max_uses=%" PRId64,
             (int64_t)count, total_uses, mean_factor, median_uses, max_uses);
}

void met_record(const Record *record, char *line, size_t size)
{
    snprintf(line, size,
             "ITEM id=%s category=%s from=%s to=%s factor=%" PRId64
             " offset=%" PRId64 " uses=%" PRId64,
             record->id, record->category, record->from, record->to,
             record->factor, record->offset, record->uses);
}

void met_ranks(const Record *records, size_t count, OutBuf *out)
{
    char line[MAX_OUT_LEN];
    snprintf(line, sizeof(line), "TOP count=%" PRId64, (int64_t)count);
    out_push(out, line);
    for (size_t index = 0; index < count; ++index) {
        snprintf(line, sizeof(line),
                 "RANK rank=%" PRId64 " id=%s category=%s uses=%" PRId64,
                 (int64_t)(index + 1), records[index].id,
                 records[index].category, records[index].uses);
        out_push(out, line);
    }
}
