#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int left_value = *(const int *)left;
    int right_value = *(const int *)right;
    if (left_value < right_value) {
        return -1;
    }
    if (left_value > right_value) {
        return 1;
    }
    return 0;
}


void analytics_stats(void) {
    int count = store_count();
    int total_minutes = 0;
    int total_rating = 0;
    for (int index = 0; index < count; index += 1) {
        total_minutes += g_store.items[index].minutes;
        total_rating += g_store.items[index].rating;
    }
    int median_x2 = 0;
    if (count > 0) {
        int *minutes = (int *)malloc((size_t)count * sizeof(int));
        if (minutes == NULL) {
            printf("ERR LIMIT\n");
            return;
        }
        for (int index = 0; index < count; index += 1) {
            minutes[index] = g_store.items[index].minutes;
        }
        qsort(minutes, (size_t)count, sizeof(int), compare_ints);
        int middle = count / 2;
        if (count % 2 == 1) {
            median_x2 = minutes[middle] * 2;
        } else {
            median_x2 = minutes[middle - 1] + minutes[middle];
        }
        free(minutes);
    }
    int avg_rating = 0;
    if (count > 0) {
        avg_rating = (total_rating * 100) / count;
    }
    printf("STATS %d|%d|%d|%d\n", count, avg_rating, median_x2, total_minutes);
    char *categories[MAX_ITEMS];
    int counts[MAX_ITEMS];
    int sums[MAX_ITEMS];
    int group_count = 0;
    for (int index = 0; index < count; index += 1) {
        const char *category = g_store.items[index].category;
        int found = -1;
        for (int group = 0; group < group_count; group += 1) {
            if (strcmp(categories[group], category) == 0) {
                found = group;
                break;
            }
        }
        if (found < 0) {
            found = group_count;
            categories[found] = g_store.items[index].category;
            counts[found] = 0;
            sums[found] = 0;
            group_count += 1;
        }
        counts[found] += 1;
        sums[found] += g_store.items[index].rating;
    }
    for (int group = 0; group < group_count; group += 1) {
        int best = group;
        for (int candidate = group + 1; candidate < group_count; candidate += 1) {
            if (strcmp(categories[candidate], categories[best]) < 0) {
                best = candidate;
            }
        }
        if (best != group) {
            char *name_swap = categories[group];
            categories[group] = categories[best];
            categories[best] = name_swap;
            int count_swap = counts[group];
            counts[group] = counts[best];
            counts[best] = count_swap;
            int sum_swap = sums[group];
            sums[group] = sums[best];
            sums[best] = sum_swap;
        }
        int category_avg = (sums[group] * 100) / counts[group];
        printf("CAT %s|%d|%d\n", categories[group], counts[group], category_avg);
    }
}
