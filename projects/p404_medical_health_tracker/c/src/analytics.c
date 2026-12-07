#include "app.h"

static int compare_long_long(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static long long median_value(long long *values, int count) {
    int middle = 0;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_long_long);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2LL;
}

void cmd_stats(State *state, char **args, int argc) {
    long long start = 0;
    long long end = 0;
    long long total_steps = 0;
    long long total_sleep = 0;
    long long total_calories = 0;
    long long total_stress = 0;
    long long total_score = 0;
    long long average_steps = 0;
    long long average_score = 0;
    long long outliers = 0;
    int count = 0;
    int index = 0;
    int best = 0;
    int worst = 0;
    Record rows[MAX_RECORDS];
    long long values[MAX_RECORDS];
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_date(args[0], &start) || !parse_date(args[1], &end)) {
        printf("ERR DATE\n");
        return;
    }
    if (start > end) {
        printf("ERR RANGE\n");
        return;
    }
    count = range_collect(state, start, end, rows);
    if (count == 0) {
        printf("STATS 0\n");
        return;
    }
    for (index = 0; index < count; ++index) {
        total_steps += rows[index].steps;
        total_sleep += rows[index].sleep;
        total_calories += rows[index].calories;
        total_stress += rows[index].stress;
        total_score += record_score(&rows[index]);
        values[index] = rows[index].steps;
    }
    average_steps = total_steps / count;
    average_score = total_score / count;
    for (index = 0; index < count; ++index) {
        if (rows[index].steps * 2LL > average_steps * 3LL) {
            outliers += 1;
        }
        if (record_score(&rows[index]) > record_score(&rows[best]) ||
            (record_score(&rows[index]) == record_score(&rows[best]) &&
             rows[index].id < rows[best].id)) {
            best = index;
        }
        if (record_score(&rows[index]) < record_score(&rows[worst]) ||
            (record_score(&rows[index]) == record_score(&rows[worst]) &&
             rows[index].id < rows[worst].id)) {
            worst = index;
        }
    }
    printf("STATS %d\n", count);
    printf("TOTAL steps %lld\n", total_steps);
    printf("TOTAL sleep %lld\n", total_sleep);
    printf("TOTAL calories %lld\n", total_calories);
    printf("TOTAL stress %lld\n", total_stress);
    printf("AVG steps %lld\n", average_steps);
    printf("AVG score %lld\n", average_score);
    printf("MEDIAN steps %lld\n", median_value(values, count));
    printf("OUTLIERS steps %lld\n", outliers);
    printf("BEST score %lld %d\n", rows[best].id,
           record_score(&rows[best]));
    printf("WORST score %lld %d\n", rows[worst].id,
           record_score(&rows[worst]));
}
