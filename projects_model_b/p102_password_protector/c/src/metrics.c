#include "common.h"

void met_format_record(const Record *row, char *buffer, size_t cap) {
    const char *verdict = dom_policy_ok(row) ? "OK" : "FAIL";
    snprintf(buffer, cap,
             "REC id=%s service=%s score=%" PRId64 " status=%s age=%" PRId64
             " version=%" PRId64 " policy=%s",
             row->ident, row->service, row->score, row->status, row->age,
             row->version, verdict);
}

void met_format_rank(int64_t rank, const Record *row, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "RANK rank=%" PRId64 " id=%s score=%" PRId64 " age=%" PRId64
             " status=%s", rank, row->ident, row->score, row->age, row->status);
}

int64_t met_median(const int64_t *values, int64_t count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int64_t met_percentile_nearest(const int64_t *values, int64_t count,
                               int64_t percent) {
    int64_t rank;
    int64_t index;
    if (count == 0) {
        return 0;
    }
    rank = (percent * count + 99) / 100;
    index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

static int cmp_score(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

AuditReport met_compute_report(Registry *registry) {
    AuditReport data;
    Record *rows;
    int64_t count = 0;
    int64_t *scores = NULL;
    int64_t index;
    int64_t total = 0;
    memset(&data, 0, sizeof(data));
    rows = reg_active_rows(registry, &count);
    if (!err_ok()) {
        return data;
    }
    data.total = count;
    if (count > 0) {
        scores = (int64_t *)malloc((size_t)count * sizeof(int64_t));
        if (scores == NULL) {
            free(rows);
            err_set(ST_INTERNAL, "INTERNAL");
            return data;
        }
    }
    for (index = 0; index < count; ++index) {
        const Record *row = &rows[index];
        if (strcmp(row->status, STATUS_STRONG) == 0) {
            data.strong += 1;
        } else if (strcmp(row->status, STATUS_FAIR) == 0) {
            data.fair += 1;
        } else if (strcmp(row->status, STATUS_WEAK) == 0) {
            data.weak += 1;
        } else if (strcmp(row->status, STATUS_EXPIRED) == 0) {
            data.expired += 1;
        }
        scores[index] = row->score;
        if (strcmp(row->status, STATUS_WEAK) == 0 ||
            strcmp(row->status, STATUS_EXPIRED) == 0) {
            data.at_risk += 1;
        }
    }
    qsort(scores, (size_t)count, sizeof(int64_t), cmp_score);
    for (index = 0; index < count; ++index) {
        total += scores[index];
    }
    data.mean = count > 0 ? total / count : 0;
    data.median = met_median(scores, count);
    data.p90 = met_percentile_nearest(scores, count, 90);
    data.services = reg_service_count(registry);
    free(scores);
    free(rows);
    return data;
}

void met_render_report(Registry *registry) {
    AuditReport data = met_compute_report(registry);
    if (!err_ok()) {
        return;
    }
    printf("TOTAL %" PRId64 "\n", data.total);
    printf("STRONG %" PRId64 "\n", data.strong);
    printf("FAIR %" PRId64 "\n", data.fair);
    printf("WEAK %" PRId64 "\n", data.weak);
    printf("EXPIRED %" PRId64 "\n", data.expired);
    printf("AT_RISK %" PRId64 "\n", data.at_risk);
    printf("MEAN %" PRId64 "\n", data.mean);
    printf("MEDIAN %" PRId64 "\n", data.median);
    printf("P90 %" PRId64 "\n", data.p90);
    printf("SERVICES %" PRId64 "\n", data.services);
}
