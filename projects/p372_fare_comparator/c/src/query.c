#include "app.h"

static int compare_plan_ids(const void *left, const void *right) {
    const Plan *a = (const Plan *)left;
    const Plan *b = (const Plan *)right;
    return strcmp(a->id, b->id);
}

static int compare_trip_ids(const void *left, const void *right) {
    const Trip *a = (const Trip *)left;
    const Trip *b = (const Trip *)right;
    return strcmp(a->id, b->id);
}

int visible_plans(Store *store, const char *mode, Plan *out) {
    int count = 0;
    int i = 0;
    while (i < store->plan_count) {
        Plan *plan = &store->plans[i];
        if (mode[0] == '\0' || strcmp(mode, "ALL") == 0 || strcmp(mode, plan->mode) == 0) {
            out[count] = *plan;
            count += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)count, sizeof(Plan), compare_plan_ids);
    return count;
}

int visible_trips(Store *store, Trip *out) {
    int i = 0;
    while (i < store->trip_count) {
        out[i] = store->trips[i];
        i += 1;
    }
    qsort(out, (size_t)store->trip_count, sizeof(Trip), compare_trip_ids);
    return store->trip_count;
}

ModeCounts mode_counts(const Plan *plans, int count) {
    ModeCounts counts;
    counts.public_count = 0;
    counts.rideshare_count = 0;
    counts.taxi_count = 0;
    int i = 0;
    while (i < count) {
        if (strcmp(plans[i].mode, "PUBLIC") == 0) {
            counts.public_count += 1;
        } else if (strcmp(plans[i].mode, "RIDESHARE") == 0) {
            counts.rideshare_count += 1;
        } else if (strcmp(plans[i].mode, "TAXI") == 0) {
            counts.taxi_count += 1;
        }
        i += 1;
    }
    return counts;
}

const char *parse_stats_mode(char *tokens[], int count, char *mode) {
    mode[0] = '\0';
    if (count == 1) {
        return NULL;
    }
    if (count != 2) {
        return "ARGS";
    }
    char normalized[12];
    if (!normalize_mode(tokens[1], normalized)) {
        return "MODE";
    }
    if (strcmp(normalized, "ALL") != 0) {
        strncpy(mode, normalized, 11);
        mode[11] = '\0';
    }
    return NULL;
}
