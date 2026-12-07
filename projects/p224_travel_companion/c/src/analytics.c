#include "app.h"

int duration_of(const Leg *leg) {
    return leg->end - leg->start;
}

long long speed_index(const Leg *leg) {
    int dur = leg->end - leg->start;
    if (dur <= 0) {
        return 0;
    }
    return ((long long)leg->dist * 6000) / dur;
}

long long value_of(const Leg *leg) {
    return speed_index(leg) + ((long long)leg->dist * 50) / (leg->cost + 1);
}

static int lower_median(int *values, int count) {
    int i = 0;
    int j = 0;
    for (i = 1; i < count; i += 1) {
        int key = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    if (count == 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

int stats_report(Store *st) {
    long long total_dist = 0;
    long long total_dur = 0;
    long long total_cost = 0;
    long long best_value = -1;
    const Leg *best = NULL;
    int durations[MAX_ROUTES];
    int i = 0;
    if (st->count == 0) {
        printf("STATS 0 0 0 0 0 0 0 -\n");
        printf("MODES 0 0 0 0 0 0\n");
        return 1;
    }
    for (i = 0; i < st->count; i += 1) {
        Leg *leg = &st->routes[i];
        long long cand = value_of(leg);
        total_dist += leg->dist;
        total_cost += leg->cost;
        durations[i] = duration_of(leg);
        total_dur += durations[i];
        if (cand > best_value) {
            best = leg;
            best_value = cand;
        }
    }
    printf("STATS %d %lld %lld %lld %lld %d %lld %s\n", st->count, total_dist,
           total_dur, total_cost, total_dur / st->count,
           lower_median(durations, st->count), total_cost / st->count,
           best->id);
    printf("MODES %d %d %d %d %d %d\n", count_mode(st, "walk"),
           count_mode(st, "bike"), count_mode(st, "bus"), count_mode(st, "train"),
           count_mode(st, "car"), count_mode(st, "ferry"));
    return 1;
}

int count_mode(Store *st, const char *mode) {
    int i = 0;
    int tally = 0;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->routes[i].mode, mode) == 0) {
            tally += 1;
        }
    }
    return tally;
}
