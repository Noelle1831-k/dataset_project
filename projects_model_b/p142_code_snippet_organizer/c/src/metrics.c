#include "common.h"
#include <stdarg.h>

void met_emit(OutBuf *out, const char *fmt, ...)
{
    va_list args;
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], OUT_LINE_MAX, fmt, args);
    va_end(args);
    out->count++;
}

Stats met_evaluate(const int64_t *scores, int n)
{
    static int64_t values[REGISTRY_MAX];
    Stats stats;
    int64_t total = 0;
    memset(&stats, 0, sizeof stats);
    if (n <= 0) {
        return stats;
    }
    for (int index = 0; index < n; index++) {
        values[index] = scores[index];
    }
    for (int index = 1; index < n; index++) {
        int64_t hold = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > hold) {
            values[slot + 1] = values[slot];
            slot--;
        }
        values[slot + 1] = hold;
    }
    stats.count = (int64_t)n;
    for (int index = 0; index < n; index++) {
        total += values[index];
    }
    stats.mean = total / stats.count;
    if (n % 2 == 1) {
        stats.median = values[n / 2];
    } else {
        stats.median = (values[n / 2 - 1] + values[n / 2]) / 2;
    }
    int64_t mark = (9 * stats.count + 9) / 10 - 1;
    if (mark < 0) {
        mark = 0;
    }
    stats.p90 = values[(int)mark];
    for (int index = 0; index < n; index++) {
        if (values[index] * 4 < stats.mean * 3) {
            stats.outliers++;
        }
    }
    return stats;
}

void met_report(const Registry *reg, OutBuf *out)
{
    static int64_t scores[REGISTRY_MAX];
    char rendered[LANGS_TOTAL * (LANG_NAME_MAX + 10) + 1];
    int count = 0;
    int used = 0;
    Stats stats;
    for (int index = 0; index < REGISTRY_MAX; index++) {
        if (reg->items[index].used) {
            scores[count] = reg->items[index].score;
            count++;
        }
    }
    stats = met_evaluate(scores, count);
    met_emit(out,
             "REPORT count=%" PRId64 " langs=%d mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " outliers=%" PRId64,
             stats.count, reg->lang_total, stats.mean, stats.median, stats.p90, stats.outliers);
    if (reg->lang_total == 0) {
        met_emit(out, "LANGS");
        return;
    }
    rendered[0] = '\0';
    for (int index = 0; index < reg->lang_total; index++) {
        if (index > 0 && used + 1 < (int)sizeof rendered) {
            rendered[used] = ' ';
            used++;
            rendered[used] = '\0';
        }
        int wrote = snprintf(rendered + used, sizeof rendered - (size_t)used, "%s=%d",
                             reg->lang_names[index], reg->lang_counts[index]);
        if (wrote > 0) {
            used += wrote;
        }
    }
    met_emit(out, "LANGS %s", rendered);
}
