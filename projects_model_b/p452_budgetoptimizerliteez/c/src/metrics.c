#include "common.h"

static int compare_i64(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return (a > b) - (a < b);
}

void met_report(Registry *registry) {
    size_t active_count = 0;
    Budget **active = reg_active(registry, &active_count);
    if (active_count == 0) {
        printf("OK REPORT\n");
        printf("TOTAL limit=0 spent=0 usage_bp=0\n");
        printf("MEAN usage_bp=0\n");
        printf("MEDIAN usage_bp=0\n");
        printf("P90 usage_bp=0\n");
        printf("OUTLIERS count=0\n");
        printf("STATUS under=0 near=0 over=0\n");
        printf("TOP id=- usage_bp=0 limit=0\n");
        free(active);
        return;
    }
    i64 limit_total = 0;
    i64 spent_total = 0;
    i64 under_count = 0;
    i64 near_count = 0;
    i64 over_count = 0;
    i64 outliers = 0;
    i64 mean = 0;
    i64 *usages = (i64 *)malloc(active_count * sizeof(i64));
    if (usages == NULL) {
        free(active);
        return;
    }
    Budget *best = active[0];
    i64 best_bp = dom_usage_bp(best);
    for (size_t index = 0; index < active_count; index++) {
        Budget *budget = active[index];
        i64 bp = dom_usage_bp(budget);
        BudgetState state = dom_state_for(bp);
        limit_total += budget->limit;
        spent_total += budget->spent;
        usages[index] = bp;
        mean += bp;
        if (bp >= OUTLIER_FLOOR) {
            outliers++;
        }
        if (state == STATE_UNDER) {
            under_count++;
        } else if (state == STATE_NEAR) {
            near_count++;
        } else {
            over_count++;
        }
        if (bp > best_bp || (bp == best_bp && strcmp(budget->id, best->id) < 0)) {
            best = budget;
            best_bp = bp;
        }
    }
    qsort(usages, active_count, sizeof(i64), compare_i64);
    i64 median;
    size_t middle = active_count / 2;
    if (active_count % 2 == 1) {
        median = usages[middle];
    } else {
        median = (usages[middle - 1] + usages[middle]) / 2;
    }
    i64 rank = (9 * (i64)active_count + 9) / 10 - 1;
    if (rank < 0) {
        rank = 0;
    }
    i64 p90 = usages[(size_t)rank];
    i64 aggregate = (spent_total * 10000LL) / limit_total;
    mean /= (i64)active_count;
    printf("OK REPORT\n");
    printf("TOTAL limit=%" PRId64 " spent=%" PRId64 " usage_bp=%" PRId64 "\n",
           limit_total, spent_total, aggregate);
    printf("MEAN usage_bp=%" PRId64 "\n", mean);
    printf("MEDIAN usage_bp=%" PRId64 "\n", median);
    printf("P90 usage_bp=%" PRId64 "\n", p90);
    printf("OUTLIERS count=%" PRId64 "\n", outliers);
    printf("STATUS under=%" PRId64 " near=%" PRId64 " over=%" PRId64 "\n",
           under_count, near_count, over_count);
    printf("TOP id=%s usage_bp=%" PRId64 " limit=%" PRId64 "\n",
           best->id, best_bp, best->limit);
    free(usages);
    free(active);
}
