#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int64_t median_of(int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void met_report(const Registry *registry) {
    if (registry->count == 0) {
        printf("REPORT count=0 avg=0 median=0 cultures=0\n");
        return;
    }
    int64_t total = 0;
    int64_t *scores = malloc((size_t)registry->count * sizeof(int64_t));
    if (scores == NULL) {
        printf("ERR BAD_ARG\n");
        return;
    }
    for (int index = 0; index < registry->count; index += 1) {
        total += registry->data[index].score;
        scores[index] = registry->data[index].score;
    }
    printf("REPORT count=%d avg=%" PRId64 " median=%" PRId64 " cultures=%d\n",
        registry->count, total / registry->count,
        median_of(scores, registry->count), reg_culture_count(registry));
    free(scores);
}

void met_inspect(Registry *registry, char **args, int count) {
    if (count != 1) {
        printf("ERR BAD_ARG\n");
        return;
    }
    DomItem *item = reg_get(registry, args[0]);
    if (item == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    char line[512];
    dom_format_item(item, line, sizeof(line));
    printf("%s\n", line);
}
