#include "app.h"

static int compare_sizes(const void *left_ptr, const void *right_ptr) {
    long long left = *(const long long *)left_ptr;
    long long right = *(const long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

long long integer_median(long long *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(long long), compare_sizes);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void print_stats(FileStore *store) {
    size_t count = store->count;
    long long *sizes = NULL;
    if (count > 0) {
        sizes = malloc(count * sizeof(long long));
        if (sizes == NULL) {
            return;
        }
    }
    long long total = 0;
    for (size_t index = 0; index < count; index++) {
        sizes[index] = store->files[index].size;
        total += store->files[index].size;
    }
    long long mean = count > 0 ? total / (long long)count : 0;
    long long median = integer_median(sizes, count);
    const char *kinds[3] = {"content", "name", "size"};
    long long group_counts[3] = {0, 0, 0};
    long long wastes[3] = {0, 0, 0};
    for (int kind_index = 0; kind_index < 3; kind_index++) {
        if (count == 0) {
            continue;
        }
        DuplicateGroup *groups = malloc(count * sizeof(DuplicateGroup));
        if (groups == NULL) {
            continue;
        }
        size_t used = group_duplicates(store->files, count, kinds[kind_index], groups, count);
        group_counts[kind_index] = (long long)used;
        for (size_t index = 0; index < used; index++) {
            wastes[kind_index] += groups[index].wasted;
            free(groups[index].ids);
        }
        free(groups);
    }
    printf("FILES %zu\n", count);
    printf("TOTAL %lld\n", total);
    printf("MEAN %lld\n", mean);
    printf("MEDIAN %lld\n", median);
    printf("GROUPS content=%lld name=%lld size=%lld\n", group_counts[0], group_counts[1], group_counts[2]);
    printf("WASTED content=%lld name=%lld size=%lld\n", wastes[0], wastes[1], wastes[2]);
    free(sizes);
}
