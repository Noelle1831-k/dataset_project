#include "common.h"

static void met_sort(int64_t *values, int count) {
    int index;
    for (index = 1; index < count; ++index) {
        int64_t key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
}

int64_t met_median(int64_t *values, int count) {
    int middle;
    if (count == 0) return 0;
    met_sort(values, count);
    middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(int64_t *values, int count, int64_t percent) {
    int64_t index;
    if (count == 0) return 0;
    met_sort(values, count);
    index = (percent * (int64_t)count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= (int64_t)count) index = (int64_t)count - 1;
    return values[index];
}

StatusCode met_report(const Registry *registry) {
    Metrics stats;
    int64_t scores[LOG_MAX_RECORDS];
    int index;
    int64_t threshold;
    memset(&stats, 0, sizeof(stats));
    stats.tick = reg_tick(registry);
    stats.total = reg_count(registry);
    if (stats.total == 0) {
        printf("REPORT total=0 open=0 resolved=0 projects=0 sum=0 mean=0 "
               "median=0 p90=0 max=0 outliers=0 tick=%" PRId64 "\n", stats.tick);
        return ST_OK;
    }
    for (index = 0; index < reg_count(registry); ++index) {
        scores[index] = dom_risk_score(&registry->items[index], stats.tick);
        if (strcmp(registry->items[index].status, "OPEN") == 0) stats.open_count += 1;
        else stats.resolved += 1;
    }
    stats.projects = reg_project_total(registry);
    for (index = 0; index < reg_count(registry); ++index) stats.sum += scores[index];
    stats.mean = stats.sum / stats.total;
    threshold = stats.mean + 1500;
    for (index = 0; index < reg_count(registry); ++index) {
        if (scores[index] >= threshold) stats.outliers += 1;
    }
    stats.maximum = scores[0];
    for (index = 1; index < reg_count(registry); ++index) {
        if (scores[index] > stats.maximum) stats.maximum = scores[index];
    }
    stats.median = met_median(scores, reg_count(registry));
    for (index = 0; index < reg_count(registry); ++index) {
        scores[index] = dom_risk_score(&registry->items[index], stats.tick);
    }
    stats.p90 = met_percentile(scores, reg_count(registry), 90);
    printf("REPORT total=%" PRId64 " open=%" PRId64 " resolved=%" PRId64
           " projects=%" PRId64 " sum=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64
           " outliers=%" PRId64 " tick=%" PRId64 "\n",
           stats.total, stats.open_count, stats.resolved, stats.projects,
           stats.sum, stats.mean, stats.median, stats.p90, stats.maximum,
           stats.outliers, stats.tick);
    return ST_OK;
}

StatusCode met_inspect(Registry *registry, const Parsed *parsed) {
    const char *const allowed[] = {"id"};
    const char *const required[] = {"id"};
    char id[LOG_ID_LEN];
    int64_t score;
    StatusCode status = lex_validate(parsed, allowed, 1, required, 1);
    ErrorRecord *record;
    if (status != ST_OK) return status;
    status = lex_decode_name(lex_value(parsed, "id"), 16, id, sizeof(id));
    if (status != ST_OK) return status;
    record = reg_get(registry, id);
    if (record == NULL) return ST_NOT_FOUND;
    score = dom_risk_score(record, reg_tick(registry));
    printf("RECORD id=%s project=%s module=%s severity=%s status=%s "
           "occurrences=%" PRId64 " msg=%s created=%" PRId64 " updated=%" PRId64
           " score=%" PRId64 " band=%s\n",
           record->id, record->project, record->module, record->severity,
           record->status, record->occurrences, record->msg, record->created,
           record->updated, score, dom_risk_band(score));
    return ST_OK;
}
