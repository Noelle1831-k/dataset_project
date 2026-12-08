#include "common.h"

static int compare_values(const void *left_ptr, const void *right_ptr) {
    const int64_t left = *(const int64_t *)left_ptr;
    const int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t met_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    return (values[(count - 1) / 2] + values[count / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, size_t count, int64_t percent) {
    int64_t raw;
    size_t index;
    if (count == 0) {
        return 0;
    }
    raw = ((int64_t)count * percent + 99) / 100 - 1;
    if (raw < 0) {
        raw = 0;
    }
    if (raw > (int64_t)count - 1) {
        raw = (int64_t)count - 1;
    }
    index = (size_t)raw;
    return values[index];
}

bool met_report(const UnitVec *units, LineList *out, ErrorCode *err) {
    int64_t *values;
    int64_t sum = 0;
    ReportData data;
    const CoverageUnit *best = NULL;
    const CoverageUnit *worst = NULL;
    size_t index;
    if (units->len == 0) {
        if (!out_add(out, "REPORT count=0 gaps=0") || !out_add(out, "EMPTY")) {
            return err_fail(err, "INTERNAL");
        }
        return true;
    }
    values = (int64_t *)malloc(units->len * sizeof(int64_t));
    if (values == NULL) {
        return err_fail(err, "INTERNAL");
    }
    memset(&data, 0, sizeof(data));
    data.count = units->len;
    for (index = 0; index < units->len; ++index) {
        const CoverageUnit *unit = &units->items[index];
        values[index] = unit->bps;
        data.total += unit->total;
        data.covered += unit->covered;
        if (unit->band == BAND_GAP) {
            data.gaps += 1;
        }
        if (best == NULL || unit->bps > best->bps ||
            (unit->bps == best->bps && strcmp(unit->id, best->id) < 0)) {
            best = unit;
        }
        if (worst == NULL || unit->bps < worst->bps ||
            (unit->bps == worst->bps && strcmp(unit->id, worst->id) < 0)) {
            worst = unit;
        }
    }
    qsort(values, units->len, sizeof(int64_t), compare_values);
    for (index = 0; index < units->len; ++index) {
        sum += values[index];
    }
    data.overall = dom_coverage_bps(data.total, data.covered);
    data.mean = sum / (int64_t)units->len;
    data.median = met_median(values, units->len);
    data.p90 = met_percentile(values, units->len, 90);
    data.best = *best;
    data.worst = *worst;
    free(values);
    if (!out_addf(out, "REPORT count=%zu gaps=%zu", data.count, data.gaps) ||
        !out_addf(out, "TOTAL lines=%" PRId64 " covered=%" PRId64 " bps=%" PRId64,
                  data.total, data.covered, data.overall) ||
        !out_addf(out, "MEAN bps=%" PRId64 " MEDIAN bps=%" PRId64 " P90 bps=%" PRId64,
                  data.mean, data.median, data.p90) ||
        !out_addf(out, "BEST id=%s bps=%" PRId64, data.best.id, data.best.bps) ||
        !out_addf(out, "WORST id=%s bps=%" PRId64, data.worst.id, data.worst.bps)) {
        return err_fail(err, "INTERNAL");
    }
    return true;
}
