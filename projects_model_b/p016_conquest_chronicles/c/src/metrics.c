#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

void met_render_report(Registry *registry, const Province *ranked,
                       size_t ranked_count) {
    Totals total = reg_totals(registry);
    int64_t *values = NULL;
    if (registry->count > 0) {
        values = (int64_t *)malloc(registry->count * sizeof(int64_t));
    }
    for (size_t index = 0; index < registry->count; index++) {
        values[index] = registry->items[index].garrison;
    }
    if (registry->count > 1) {
        qsort(values, registry->count, sizeof(int64_t), compare_i64);
    }
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    if (registry->count > 0) {
        mean = total.garrison / (int64_t)registry->count;
        median = values[(registry->count - 1) / 2];
        p90 = values[((registry->count - 1) * 9) / 10];
    }
    printf("TOTAL %zu\n", registry->count);
    printf("SUM garrison=%" PRId64 " resource=%" PRId64 " tech=%" PRId64 "\n",
           total.garrison, total.resource, total.tech);
    printf("MEAN garrison=%" PRId64 "\n", mean);
    printf("MEDIAN garrison=%" PRId64 "\n", median);
    printf("P90 garrison=%" PRId64 "\n", p90);
    int64_t rollup[3][2];
    reg_owner_rollup(registry, rollup);
    size_t owners = 0;
    for (int64_t owner = 0; owner < 3; owner++) {
        if (rollup[owner][0] > 0) {
            owners++;
        }
    }
    printf("OWNERS %zu\n", owners);
    for (int64_t owner = 0; owner < 3; owner++) {
        if (rollup[owner][0] > 0) {
            printf("OWNER %" PRId64 " %" PRId64 " %" PRId64 "\n",
                   owner, rollup[owner][0], rollup[owner][1]);
        }
    }
    for (size_t index = 0; index < ranked_count; index++) {
        printf("TOP %zu %" PRId64 " %" PRId64 "\n", index + 1,
               ranked[index].pid, dom_score(&ranked[index]));
    }
    free(values);
}
