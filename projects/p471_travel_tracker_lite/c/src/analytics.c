#include "app.h"

/* Integer-only aggregate report over the whole trip container. */

static int ll_cmp(const void *pa, const void *pb) {
    long long left = *(const long long *)pa;
    long long right = *(const long long *)pb;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int text_cmp(const void *pa, const void *pb) {
    return strcmp((const char *)pa, (const char *)pb);
}

long long median_of(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int outlier_count(const Store *store, long long median) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        long long budget = store->trips[i].budget;
        if (budget > 0 && budget > 2 * median) {
            total += 1;
        }
    }
    return total;
}

void favorite_activity(const Store *store, char *name, size_t size, long long *count) {
    char names[MAX_TRIPS * MAX_ACTS][ACT_MAX + 1];
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Trip *trip = &store->trips[i];
        for (int j = 0; j < trip->nacts; j += 1) {
            strcpy(names[total], trip->acts[j]);
            total += 1;
        }
    }
    qsort(names, (size_t)total, sizeof(names[0]), text_cmp);
    const char *best = "-";
    long long best_count = 0;
    int i = 0;
    while (i < total) {
        int j = i + 1;
        while (j < total && strcmp(names[j], names[i]) == 0) {
            j += 1;
        }
        long long run = (long long)(j - i);
        if (run > best_count) {
            best_count = run;
            best = names[i];
        }
        i = j;
    }
    snprintf(name, size, "%s", best);
    *count = best_count;
}

void render_stats(const Store *store) {
    long long past = 0;
    long long future = 0;
    long long active = 0;
    long long budgets[MAX_TRIPS];
    long long budget_sum = 0;
    long long score_sum = 0;
    long long max_score = 0;
    long long duration = 0;
    long long flagged = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Trip *trip = &store->trips[i];
        const char *status = status_of(trip);
        if (strcmp(status, "PAST") == 0) {
            past += 1;
        } else if (strcmp(status, "FUTURE") == 0) {
            future += 1;
        } else {
            active += 1;
        }
        budgets[i] = trip->budget;
        budget_sum += trip->budget;
        score_sum += trip->score;
        if (trip->score > max_score) {
            max_score = trip->score;
        }
        duration += duration_of(trip);
        if (is_flagged(trip)) {
            flagged += 1;
        }
    }
    qsort(budgets, (size_t)store->count, sizeof(long long), ll_cmp);
    long long median = median_of(budgets, store->count);
    long long avg_budget = 0;
    long long avg_score = 0;
    if (store->count > 0) {
        avg_budget = budget_sum / store->count;
        avg_score = score_sum / store->count;
    }
    char fav[ACT_MAX + 1];
    long long fav_count = 0;
    favorite_activity(store, fav, sizeof(fav), &fav_count);
    printf("TOTAL %d\n", store->count);
    printf("PAST %lld\n", past);
    printf("FUTURE %lld\n", future);
    printf("ACTIVE %lld\n", active);
    printf("BUDGET %lld\n", budget_sum);
    printf("AVGBUDGET %lld\n", avg_budget);
    printf("MEDIANBUDGET %lld\n", median);
    printf("MAXSCORE %lld\n", max_score);
    printf("AVGSCORE %lld\n", avg_score);
    printf("DURATION %lld\n", duration);
    printf("FLAGGED %lld\n", flagged);
    printf("OUTLIERS %d\n", outlier_count(store, median));
    printf("FAVACT %s %lld\n", fav, fav_count);
}
