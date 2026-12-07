#include "app.h"

static int compare_score(const void *left, const void *right) {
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

int lower_median(const int *values, int count) {
    int index = (count - 1) / 2;
    return values[index];
}

void print_profile(const Store *store) {
    Record all[MAX_RECORDS];
    int count = store_all(store, all);
    int missing_name = 0;
    int missing_score = 0;
    int missing_city = 0;
    for (int i = 0; i < count; i += 1) {
        if (strcmp(all[i].name, "_") == 0) {
            missing_name += 1;
        }
        if (all[i].score < 0) {
            missing_score += 1;
        }
        if (strcmp(all[i].city, "_") == 0) {
            missing_city += 1;
        }
    }
    printf("COUNT %d\n", store_count(store));
    printf("MISSING name=%d score=%d city=%d\n", missing_name, missing_score,
        missing_city);

    int scores[MAX_RECORDS];
    int score_count = 0;
    for (int i = 0; i < count; i += 1) {
        if (all[i].score >= 0) {
            scores[score_count] = all[i].score;
            score_count += 1;
        }
    }
    if (score_count == 0) {
        printf("SCORE min=- max=- mean=- median=- q1=- q3=-\n");
    } else {
        qsort(scores, (size_t)score_count, sizeof(int), compare_score);
        int total = 0;
        for (int i = 0; i < score_count; i += 1) {
            total += scores[i];
        }
        int mean = total / score_count;
        int median = lower_median(scores, score_count);
        int half = score_count / 2;
        int q1 = scores[0];
        int q3 = scores[0];
        if (half > 0) {
            q1 = lower_median(scores, half);
            int start = score_count - half;
            q3 = lower_median(&scores[start], half);
        }
        int iqr = q3 - q1;
        int low2 = 2 * q1 - 3 * iqr;
        int high2 = 2 * q3 + 3 * iqr;
        printf("SCORE min=%d max=%d mean=%d median=%d q1=%d q3=%d\n",
            scores[0], scores[score_count - 1], mean, median, q1, q3);
        int outlier_count = 0;
        for (int i = 0; i < count; i += 1) {
            if (all[i].score >= 0) {
                int twice = 2 * all[i].score;
                if (twice < low2 || twice > high2) {
                    outlier_count += 1;
                }
            }
        }
        printf("OUTLIERS count=%d ids=", outlier_count);
        if (outlier_count == 0) {
            printf("-");
        } else {
            int written = 0;
            for (int i = 0; i < count; i += 1) {
                if (all[i].score < 0) {
                    continue;
                }
                int twice = 2 * all[i].score;
                if (twice < low2 || twice > high2) {
                    if (written > 0) {
                        printf(",");
                    }
                    printf("%d", all[i].id);
                    written += 1;
                }
            }
        }
        printf("\n");
    }

    char cities[MAX_RECORDS][MAX_TOKEN + 1];
    int city_counts[MAX_RECORDS];
    int city_count = 0;
    for (int i = 0; i < count; i += 1) {
        if (strcmp(all[i].city, "_") == 0) {
            continue;
        }
        int found = -1;
        for (int j = 0; j < city_count; j += 1) {
            if (strcmp(cities[j], all[i].city) == 0) {
                found = j;
                break;
            }
        }
        if (found >= 0) {
            city_counts[found] += 1;
        } else {
            memcpy(cities[city_count], all[i].city, strlen(all[i].city) + 1);
            city_counts[city_count] = 1;
            city_count += 1;
        }
    }
    if (city_count == 0) {
        printf("CITIES unique=0 top=-:0\n");
    } else {
        int best = 0;
        for (int i = 1; i < city_count; i += 1) {
            if (city_counts[i] > city_counts[best] ||
                (city_counts[i] == city_counts[best] &&
                 strcmp(cities[i], cities[best]) < 0)) {
                best = i;
            }
        }
        printf("CITIES unique=%d top=%s:%d\n", city_count, cities[best],
            city_counts[best]);
    }
}
