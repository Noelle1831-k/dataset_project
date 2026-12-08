#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

void met_evaluate(const Threat *items, int count, Metrics *out) {
    memset(out, 0, sizeof(*out));
    out->total = (int64_t)count;
    if (count == 0) return;
    int64_t risks[MAX_ITEMS];
    int64_t sum = 0;
    for (int index = 0; index < count; ++index) {
        risks[index] = items[index].risk;
        sum += items[index].risk;
        if (!items[index].quarantined) ++out->active;
        out->threats += items[index].threats;
        if (items[index].risk >= 8000) ++out->high;
        int prior_match = 0;
        for (int prior = 0; prior < index && !prior_match; ++prior) {
            if (strcmp(items[prior].zone, items[index].zone) == 0) {
                prior_match = 1;
            }
        }
        if (!prior_match) ++out->zones;
    }
    qsort(risks, (size_t)count, sizeof(int64_t), compare_i64);
    out->quarantined = out->total - out->active;
    out->avg = sum / out->total;
    out->median = risks[count / 2];
    if (count % 2 == 0) {
        out->median = (risks[count / 2 - 1] + out->median) / 2;
    }
    out->p90 = risks[(9 * (count - 1)) / 10];
    out->min = risks[0];
    out->max = risks[count - 1];
}

void met_row(const Threat *item, char *out, size_t cap) {
    snprintf(out, cap, "ROW %s %s %" PRId64 " %" PRId64 " %s",
             item->id, item->zone, item->risk, item->threats,
             dom_status(item));
}

void met_rank(int position, const Threat *item, char *out, size_t cap) {
    snprintf(out, cap, "RANK %d %s %" PRId64 " %" PRId64,
             position, item->id, item->risk, item->threats);
}

void met_report(const Metrics *metrics, char lines[3][MAX_LINE]) {
    snprintf(lines[0], MAX_LINE, "REPORT total=%" PRId64 " active=%" PRId64
             " quarantined=%" PRId64, metrics->total, metrics->active,
             metrics->quarantined);
    snprintf(lines[1], MAX_LINE, "RISK avg=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64,
             metrics->avg, metrics->median, metrics->p90, metrics->min,
             metrics->max);
    snprintf(lines[2], MAX_LINE, "THREATS total=%" PRId64 " high=%" PRId64
             " zones=%" PRId64, metrics->threats, metrics->high,
             metrics->zones);
}
