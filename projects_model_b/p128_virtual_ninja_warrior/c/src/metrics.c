#include "common.h"

static size_t percentile_index(size_t count)
{
    size_t index;

    if (count == 0) {
        return 0;
    }
    index = (9 * count + 9) / 10 - 1;
    if (index >= count) {
        index = count - 1;
    }
    return index;
}

static int compare_score(const void *left, const void *right)
{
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

void met_report(Registry *reg)
{
    const Ninja *all[REG_CAP];
    int64_t scores[REG_CAP];
    size_t total;
    size_t active = 0;
    size_t down = 0;
    int64_t total_score = 0;
    int64_t total_missions = 0;
    int64_t average;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t outliers = 0;
    size_t i;

    total = reg_snapshot(reg, all, REG_CAP);
    reg_counts(reg, &active, &down);
    for (i = 0; i < total; i++) {
        scores[i] = all[i]->score;
        total_score += all[i]->score;
        total_missions += all[i]->missions;
    }
    if (total == 0) {
        printf("OK REPORT count=0 active=0 down=0 total_score=0 avg_score=0 "
               "median_score=0 p90=0 max_score=0 total_missions=0 outliers=0\n");
        return;
    }
    qsort(scores, total, sizeof(scores[0]), compare_score);
    average = total_score / (int64_t)total;
    median = scores[(total - 1) / 2];
    p90 = scores[percentile_index(total)];
    maximum = scores[total - 1];
    if (average > 0) {
        for (i = 0; i < total; i++) {
            if (scores[i] > average * 2) {
                outliers++;
            }
        }
    }
    printf("OK REPORT count=%zu active=%zu down=%zu total_score=%" PRId64
           " avg_score=%" PRId64 " median_score=%" PRId64 " p90=%" PRId64
           " max_score=%" PRId64 " total_missions=%" PRId64 " outliers=%" PRId64 "\n",
           total, active, down, total_score, average, median, p90, maximum,
           total_missions, outliers);
}
