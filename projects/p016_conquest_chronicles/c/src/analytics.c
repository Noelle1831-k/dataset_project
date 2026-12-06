#include "app.h"

static int compare_value(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

void analytics_run(Store *store, int count) {
    if (count != 1) {
        print_error("SYNTAX");
        return;
    }
    int total_count = store_count(store);
    if (total_count == 0) {
        printf("OK STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    int total_power = 0;
    int total_loyalty = 0;
    int total_score = 0;
    int values[MAX_ITEMS];
    for (int index = 0; index < total_count; index += 1) {
        Territory *item = &store->items[index];
        total_power += item->power;
        total_loyalty += item->loyalty;
        total_score += territory_score(item->power, item->loyalty, item->terrain);
        values[index] = item->power;
    }
    qsort(values, (size_t)total_count, sizeof(int), compare_value);
    int middle = total_count / 2;
    int median = 0;
    if (total_count % 2 == 1) {
        median = values[middle];
    } else {
        median = (values[middle - 1] + values[middle]) / 2;
    }
    int highest = values[total_count - 1];
    int lowest = values[0];
    int average_power = total_power / total_count;
    int average_loyalty = total_loyalty / total_count;
    printf("OK STATS %d %d %d %d %d %d %d %d\n", total_count, total_power,
           average_power, median, highest, lowest, average_loyalty, total_score);
}
