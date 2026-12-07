#include "common.h"

int met_percentile(const int *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int index = (count - 1) * percent / 100;
    return values[index];
}

MetSummary met_summarize(const DomScale *scale) {
    MetSummary summary;
    memset(&summary, 0, sizeof(MetSummary));
    summary.count = scale->count;
    if (scale->count == 0) {
        return summary;
    }
    int total = 0;
    for (int i = 0; i < scale->count; i++) {
        total += scale->pitches[i].pitch;
    }
    summary.min_pitch = scale->pitches[0].pitch;
    summary.max_pitch = scale->pitches[scale->count - 1].pitch;
    summary.span = dom_scale_span(scale);
    summary.mean = total / scale->count;
    int middle = scale->count / 2;
    if (scale->count % 2 == 1) {
        summary.median_x2 = scale->pitches[middle].pitch * 2;
    } else {
        summary.median_x2 = scale->pitches[middle - 1].pitch + scale->pitches[middle].pitch;
    }
    for (int i = 0; i < scale->count; i++) {
        int distance = scale->pitches[i].pitch * 2 - summary.median_x2;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > 24) {
            summary.outliers++;
        }
    }
    int distinct = 0;
    for (int i = 0; i < scale->count; i++) {
        bool seen = false;
        for (int j = 0; j < i; j++) {
            if (strcmp(scale->pitches[i].label, scale->pitches[j].label) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct++;
        }
    }
    summary.distinct = distinct;
    int values[DOM_MAX_PITCHES];
    for (int i = 0; i < scale->count; i++) {
        values[i] = scale->pitches[i].pitch;
    }
    summary.p25 = met_percentile(values, scale->count, 25);
    summary.p75 = met_percentile(values, scale->count, 75);
    return summary;
}

void met_report(const DomScale *scale, char *out, size_t cap) {
    MetSummary summary = met_summarize(scale);
    snprintf(out, cap,
             "REPORT id=%s count=%d distinct=%d min=%d max=%d span=%d mean=%d "
             "median_x2=%d p25=%d p75=%d outliers=%d",
             scale->id, summary.count, summary.distinct, summary.min_pitch,
             summary.max_pitch, summary.span, summary.mean, summary.median_x2,
             summary.p25, summary.p75, summary.outliers);
}

void met_inspect(const DomScale *scale, char *out, size_t cap) {
    char pitches[512];
    int values[DOM_MAX_PITCHES];
    int count = scale->count;
    for (int i = 0; i < count; i++) {
        values[i] = scale->pitches[i].pitch;
    }
    srch_format(values, count, pitches, sizeof(pitches));
    snprintf(out, cap, "INSPECT id=%s name=%s root=%d octaves=%d count=%d pitches=%s",
             scale->id, scale->name, scale->root, scale->octaves, count, pitches);
}
