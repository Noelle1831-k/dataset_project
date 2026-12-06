#include "app.h"

static int compare_days(const void *left_raw, const void *right_raw) {
    int left = *(const int *)left_raw;
    int right = *(const int *)right_raw;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int analytics_longest_streak(const int *days, int count) {
    int ordered[MAX_LOGS];
    int index = 0;
    while (index < count && index < MAX_LOGS) {
        ordered[index] = days[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_days);
    int longest = 0;
    int current = 0;
    int previous = 0;
    int has_previous = 0;
    index = 0;
    while (index < count) {
        if (has_previous && ordered[index] == previous + 1) {
            current += 1;
        } else {
            current = 1;
        }
        if (current > longest) {
            longest = current;
        }
        previous = ordered[index];
        has_previous = 1;
        index += 1;
    }
    return longest;
}

void analytics_compute(Store *store, const char *uid, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    strcpy(stats->uid, uid);
    strcpy(stats->favorite_eid, "-");
    Log logs[MAX_LOGS];
    int sessions = query_collect_for_user(store, uid, logs, MAX_LOGS);
    stats->sessions = sessions;
    int days[MAX_LOGS];
    int day_count = 0;
    char ids[MAX_EXERCISES][MAX_ID];
    int totals[MAX_EXERCISES];
    int id_count = 0;
    memset(ids, 0, sizeof(ids));
    memset(totals, 0, sizeof(totals));
    int index = 0;
    while (index < sessions) {
        Log *log = &logs[index];
        stats->total += log->minutes;
        int found_day = 0;
        int day_index = 0;
        while (day_index < day_count) {
            if (days[day_index] == log->day) {
                found_day = 1;
                break;
            }
            day_index += 1;
        }
        if (!found_day) {
            days[day_count] = log->day;
            day_count += 1;
        }
        const char *category = query_category_of(store, log->eid);
        if (strcmp(category, "strength") == 0) {
            stats->cat_strength += 1;
        } else if (strcmp(category, "cardio") == 0) {
            stats->cat_cardio += 1;
        } else if (strcmp(category, "mobility") == 0) {
            stats->cat_mobility += 1;
        }
        int found_id = -1;
        int id_index = 0;
        while (id_index < id_count) {
            if (strcmp(ids[id_index], log->eid) == 0) {
                found_id = id_index;
                break;
            }
            id_index += 1;
        }
        if (found_id < 0 && id_count < MAX_EXERCISES) {
            found_id = id_count;
            strcpy(ids[id_count], log->eid);
            id_count += 1;
        }
        if (found_id >= 0) {
            totals[found_id] += log->minutes;
        }
        index += 1;
    }
    stats->average = sessions > 0 ? stats->total / sessions : 0;
    stats->streak = analytics_longest_streak(days, day_count);
    stats->active_days = day_count;
    int best = 0;
    index = 0;
    while (index < id_count) {
        int better = totals[index] > best;
        if (totals[index] == best && strcmp(ids[index], stats->favorite_eid) < 0) {
            better = 1;
        }
        if (better) {
            best = totals[index];
            strcpy(stats->favorite_eid, ids[index]);
        }
        index += 1;
    }
    stats->favorite_minutes = best;
}
