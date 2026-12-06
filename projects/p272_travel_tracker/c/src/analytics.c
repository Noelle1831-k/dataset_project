#include "app.h"

static int compare_ll(const void *left, const void *right) {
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

int distinct_years(const Trip *trips, int count) {
    long long years[MAX_TRIPS];
    int index = 0;
    while (index < count && index < MAX_TRIPS) {
        years[index] = trips[index].year;
        index += 1;
    }
    qsort(years, (size_t)index, sizeof(long long), compare_ll);
    int distinct = 0;
    bool has_previous = false;
    long long previous = 0;
    int pos = 0;
    while (pos < index) {
        if (!has_previous || years[pos] != previous) {
            distinct += 1;
            previous = years[pos];
            has_previous = true;
        }
        pos += 1;
    }
    return distinct;
}

long long median_rating(const Trip *trips, int count) {
    if (count <= 0) {
        return 0;
    }
    long long ratings[MAX_TRIPS];
    int index = 0;
    while (index < count && index < MAX_TRIPS) {
        ratings[index] = trips[index].rating;
        index += 1;
    }
    qsort(ratings, (size_t)index, sizeof(long long), compare_ll);
    int slot = (index - 1) / 2;
    return ratings[slot];
}

int best_trip(const Trip *trips, int count) {
    if (count <= 0) {
        return -1;
    }
    int winner = 0;
    int index = 1;
    while (index < count) {
        long long trip_score = score(&trips[index]);
        long long winner_score = score(&trips[winner]);
        if (trip_score > winner_score) {
            winner = index;
        } else if (trip_score == winner_score &&
                   strcmp(trips[index].id, trips[winner].id) < 0) {
            winner = index;
        }
        index += 1;
    }
    return winner;
}

void handle_stats(Store *store, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    Trip ordered[MAX_TRIPS];
    int total = store_ordered(store, ordered, MAX_TRIPS);
    long long total_days = 0;
    long long total_cost = 0;
    long long total_rating = 0;
    int index = 0;
    while (index < total) {
        total_days += ordered[index].days;
        total_cost += ordered[index].cost;
        total_rating += ordered[index].rating;
        index += 1;
    }
    long long average = 0;
    if (total > 0) {
        average = total_rating / total;
    }
    char best_id[NAME_LEN];
    strcpy(best_id, "-");
    int winner = best_trip(ordered, total);
    if (winner >= 0) {
        strncpy(best_id, ordered[winner].id, NAME_LEN - 1);
        best_id[NAME_LEN - 1] = '\0';
    }
    printf("STATS trips=%d days=%lld cost=%lld avg=%lld median=%lld years=%d best=%s\n",
           total, total_days, total_cost, average,
           median_rating(ordered, total), distinct_years(ordered, total), best_id);
}

static int cheaper(const Trip *left, const Trip *right) {
    if (left->cost != right->cost) {
        return left->cost < right->cost;
    }
    return strcmp(left->id, right->id) < 0;
}

int planned_trips(Store *store, Trip *out, int max) {
    Trip ordered[MAX_TRIPS];
    int total = store_ordered(store, ordered, MAX_TRIPS);
    int chosen = 0;
    int index = 0;
    while (index < total) {
        if (ordered[index].year >= PLAN_EPOCH && chosen < max) {
            out[chosen] = ordered[index];
            chosen += 1;
        }
        index += 1;
    }
    int i = 1;
    while (i < chosen) {
        Trip probe = out[i];
        int j = i - 1;
        while (j >= 0 && cheaper(&probe, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = probe;
        i += 1;
    }
    return chosen;
}

void handle_plan(Store *store, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    if (argc != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    long long budget = 0;
    if (!parse_int(argv[0], &budget)) {
        print_error(ERR_SYNTAX);
        return;
    }
    if (budget < 0 || budget > 1000000000LL) {
        print_error(ERR_DOMAIN);
        return;
    }
    Trip planned[MAX_TRIPS];
    int total = planned_trips(store, planned, MAX_TRIPS);
    long long used = 0;
    int chosen = 0;
    char ids[MAX_TRIPS * (NAME_LEN + 1)];
    int written = 0;
    ids[0] = '\0';
    int index = 0;
    while (index < total) {
        if (used + planned[index].cost <= budget) {
            int added = snprintf(ids + written, sizeof(ids) - (size_t)written,
                                 chosen == 0 ? "%s" : ",%s", planned[index].id);
            if (added > 0) {
                written += added;
            }
            used += planned[index].cost;
            chosen += 1;
        }
        index += 1;
    }
    if (chosen == 0) {
        strcpy(ids, "-");
    }
    printf("PLAN count=%d cost=%lld ids=%s\n", chosen, used, ids);
}
