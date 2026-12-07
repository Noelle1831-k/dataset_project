#include "common.h"

static int met_int_cmp(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int met_median(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    int64_t total = (int64_t)values[middle - 1] + values[middle];
    return (int)(total / 2);
}

void met_compute(const Registry *registry, Metrics *metrics) {
    RecordList records;
    int confidences[TH_REG_CAP];
    memset(metrics, 0, sizeof(*metrics));
    reg_values(registry, &records);
    metrics->total = records.count;
    int64_t total_confidence = 0;
    for (int index = 0; index < records.count; ++index) {
        const Threat *record = &records.items[index];
        confidences[index] = record->confidence;
        total_confidence += record->confidence;
        int64_t risk = dom_risk(record);
        metrics->total_risk += risk;
        if (risk > metrics->max_risk) {
            metrics->max_risk = risk;
        }
        if (strcmp(record->status, "OPEN") == 0) metrics->open_count += 1;
        if (strcmp(record->status, "INVESTIGATING") == 0) metrics->investigating += 1;
        if (strcmp(record->status, "MITIGATED") == 0) metrics->mitigated += 1;
        if (strcmp(record->status, "CLOSED") == 0) metrics->closed += 1;
    }
    qsort(confidences, (size_t)records.count, sizeof(int), met_int_cmp);
    if (metrics->total > 0) {
        metrics->avg_confidence = (int)(total_confidence / metrics->total);
        int p90_index = (90 * (metrics->total - 1)) / 100;
        metrics->p90_confidence = confidences[p90_index];
    }
    metrics->median_confidence = met_median(confidences, metrics->total);
}

void met_render_summary(const Metrics *metrics, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT total=%d open=%d investigating=%d mitigated=%d closed=%d "
             "avg_confidence=%d median_confidence=%d p90_confidence=%d "
             "total_risk=%lld max_risk=%lld",
             metrics->total, metrics->open_count, metrics->investigating,
             metrics->mitigated, metrics->closed, metrics->avg_confidence,
             metrics->median_confidence, metrics->p90_confidence,
             (long long)metrics->total_risk, (long long)metrics->max_risk);
}

void met_render_threat(const Threat *threat, char *out, size_t cap) {
    snprintf(out, cap,
             "THREAT id=%s severity=%d confidence=%d status=%s source=%s host=%s risk=%lld",
             threat->id, threat->severity, threat->confidence, threat->status,
             threat->source, threat->host, (long long)dom_risk(threat));
}
