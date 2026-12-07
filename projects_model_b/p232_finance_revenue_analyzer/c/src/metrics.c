#include "common.h"

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

void met_filter(const Source *rows, int count)
{
    for (int i = 0; i < count; ++i) {
        printf("SRC %s %s %" PRId64 " %" PRId64 " %" PRId64 "\n",
               rows[i].id, rows[i].category, rows[i].revenue,
               rows[i].target, dom_attainment(&rows[i]));
    }
    printf("COUNT=%d\n", count);
}

void met_report(const Source *sources, int count)
{
    int64_t values[MAX_SOURCES];
    int64_t total = 0;
    int64_t target_total = 0;
    int64_t on_target = 0;
    int64_t outliers = 0;
    int64_t mean;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t bps;
    int best;
    for (int i = 0; i < count; ++i) {
        values[i] = sources[i].revenue;
        total += sources[i].revenue;
        target_total += sources[i].target;
        if (dom_over_target(&sources[i])) {
            ++on_target;
        }
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    mean = count > 0 ? total / count : 0;
    if (count > 0 && count % 2 == 1) {
        median = values[count / 2];
    } else if (count > 0) {
        median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    if (count > 0) {
        p90 = values[(9 * count + 9) / 10 - 1];
    }
    for (int i = 0; i < count; ++i) {
        if (values[i] > mean * 2) {
            ++outliers;
        }
    }
    bps = target_total > 0 ? total * 10000 / target_total : 0;
    best = srch_best(sources, count);
    printf("SOURCES=%d\n", count);
    printf("TOTAL=%" PRId64 "\n", total);
    printf("TARGET=%" PRId64 "\n", target_total);
    printf("ATTAIN_BPS=%" PRId64 "\n", bps);
    printf("MEAN=%" PRId64 "\n", mean);
    printf("MEDIAN=%" PRId64 "\n", median);
    printf("P90=%" PRId64 "\n", p90);
    printf("OUTLIERS=%" PRId64 "\n", outliers);
    printf("ON_TARGET=%" PRId64 "\n", on_target);
    printf("BELOW_TARGET=%" PRId64 "\n", (int64_t)count - on_target);
    if (best >= 0) {
        printf("TOP=%s:%" PRId64 "\n", sources[best].id, sources[best].revenue);
    } else {
        printf("TOP=-\n");
    }
}
