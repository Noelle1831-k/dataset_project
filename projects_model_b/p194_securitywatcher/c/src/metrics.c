#include "common.h"

static int met_compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

Summary met_collect(const Entity *entities, int count) {
    Summary summary = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int risks[SW_MAX_ENTITIES];
    int64_t risk_sum = 0;
    int index;
    int middle;
    int rank;
    for (index = 0; index < count; ++index) {
        risks[index] = entities[index].risk;
        risk_sum += entities[index].risk;
        if (strcmp(entities[index].status, "active") == 0) {
            summary.active += 1;
            if (entities[index].risk >= SW_HIGH_RISK) {
                summary.alerts += 1;
            }
        } else if (strcmp(entities[index].status, "quarantined") == 0) {
            summary.quarantined += 1;
        } else {
            summary.removed += 1;
        }
    }
    qsort(risks, (size_t)count, sizeof(int), met_compare_ints);
    summary.total = count;
    if (count > 0) {
        summary.avg_bp = risk_sum * 100 / summary.total;
        middle = count / 2;
        if (count % 2 == 1) {
            summary.median_bp = (int64_t)risks[middle] * 100;
        } else {
            summary.median_bp =
                ((int64_t)risks[middle - 1] + risks[middle]) * 50;
        }
        rank = (int)((9 * summary.total + 9) / 10);
        summary.p90 = risks[rank - 1];
    }
    summary.health = 10000 - summary.avg_bp - 250 * summary.alerts;
    if (summary.health < 0) {
        summary.health = 0;
    }
    return summary;
}

void met_format_report(const Summary *summary, char *line, size_t capacity) {
    snprintf(line, capacity,
             "REPORT total=%" PRId64 " active=%" PRId64
             " quarantined=%" PRId64 " removed=%" PRId64
             " alerts=%" PRId64 " avg_bp=%" PRId64
             " median_bp=%" PRId64 " p90=%" PRId64
             " health=%" PRId64,
             summary->total, summary->active, summary->quarantined,
             summary->removed, summary->alerts, summary->avg_bp,
             summary->median_bp, summary->p90, summary->health);
}

void met_print_rows(const Entity *entities, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        printf("ROW id=%s name=%s kind=%s risk=%d status=%s\n",
               entities[index].id, entities[index].name,
               entities[index].kind, entities[index].risk,
               entities[index].status);
    }
    printf("TOTAL n=%d\n", count);
}
