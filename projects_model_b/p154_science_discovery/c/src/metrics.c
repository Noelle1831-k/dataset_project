#include "common.h"

static int cmp_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_calculate(Registry *registry, MetricReport *report) {
    int64_t values[REG_CAP];
    int count = 0;
    memset(report, 0, sizeof(*report));
    for (int i = 0; i < registry->count; ++i) {
        Entity *entity = &registry->items[i];
        if (entity->state >= DOM_OPEN && entity->state <= DOM_REMOVED) {
            report->states[entity->state] += 1;
        }
        if (entity->state == DOM_REMOVED) continue;
        report->sum += entity->score;
        values[count] = entity->score;
        count += 1;
    }
    report->visible = count;
    if (count == 0) return;
    qsort(values, (size_t)count, sizeof(int64_t), cmp_value);
    report->mean = report->sum / count;
    report->median = values[(count - 1) / 2];
    int percentile = (9 * count + 9) / 10 - 1;
    report->p90 = values[percentile];
    report->min_score = values[0];
    report->max_score = values[count - 1];
    if (report->mean > 0) {
        for (int i = 0; i < count; ++i) {
            if (values[i] > report->mean * 2) report->outliers += 1;
        }
    }
}

void met_render(const MetricReport *report, char *text, size_t cap) {
    snprintf(text, cap,
             "COUNT %d\nSTATE open=%d active=%d verified=%d removed=%d\n"
             "STAT mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64
             " min=%" PRId64 " sum=%" PRId64 " outliers=%d\n",
             report->visible, report->states[DOM_OPEN], report->states[DOM_ACTIVE],
             report->states[DOM_VERIFIED], report->states[DOM_REMOVED],
             report->mean, report->median, report->p90, report->max_score,
             report->min_score, report->sum, report->outliers);
}
