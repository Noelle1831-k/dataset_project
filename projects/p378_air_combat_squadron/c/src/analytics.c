#include "app.h"

int mean_of(int total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / count;
}

int median_of(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

int count_outliers(const int *values, int count, int mean) {
    int hits = 0;
    if (mean <= 0) {
        return hits;
    }
    for (int i = 0; i < count; i++) {
        if (values[i] > mean * 2) {
            hits += 1;
        }
    }
    return hits;
}

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int cmd_stats(Squadron *sq) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    int values[MAX_PLANES];
    int count = 0;
    int kills = 0;
    int damage = 0;
    int total = 0;
    for (int i = 0; i < sq->count; i++) {
        int value = plane_power(&sq->planes[i]);
        values[count] = value;
        count++;
        total += value;
        kills += sq->planes[i].kills;
        damage += sq->planes[i].damage;
    }
    int mean = mean_of(total, count);
    qsort(values, (size_t)count, sizeof(int), int_compare);
    int median = median_of(values, count);
    int maximum = 0;
    int minimum = 0;
    if (count > 0) {
        maximum = values[count - 1];
        minimum = values[0];
    }
    int outliers = count_outliers(values, count, mean);
    printf("OK STATS %d %d %d %d %d %d %d %d %d\n", count, total, mean, median, maximum, minimum, kills, damage, outliers);
    return 0;
}
