#include "app.h"

static int compare_long(const void *left, const void *right) {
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

long long stat_median(long long *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_long);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int cmd_stats(Engine *engine, char **tokens, int count, Output *out, char *err) {
    (void)tokens;
    if (count > 1) {
        strcpy(err, "EXTRA_ARGS");
        return CMD_ERR;
    }
    long long total_time = 0;
    long long total_score = 0;
    long long total_wear = 0;
    long long best = 0;
    long long times[MAX_RACES];
    int n = engine->race_count;
    for (int i = 0; i < n; i += 1) {
        const Race *race = &engine->races[i];
        total_time += race->time;
        total_score += race->score;
        total_wear += race->wear;
        times[i] = race->time;
        if (race->score > best) {
            best = race->score;
        }
    }
    long long mean_time = 0;
    long long mean_score = 0;
    if (n > 0) {
        mean_time = total_time / (long long)n;
        mean_score = total_score / (long long)n;
    }
    long long median = stat_median(times, n);
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer),
             "STATS races=%d cars=%d tracks=%d total_time=%lld mean_time=%lld median_time=%lld best_score=%lld mean_score=%lld wear=%lld",
             n, engine->car_count, engine->track_count, total_time, mean_time,
             median, best, mean_score, total_wear);
    out_add(out, buffer);
    return CMD_OK;
}

int cmd_state(Engine *engine, char **tokens, int count, Output *out, char *err) {
    (void)tokens;
    if (count > 1) {
        strcpy(err, "EXTRA_ARGS");
        return CMD_ERR;
    }
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "STATE cars=%d tracks=%d races=%d",
             engine->car_count, engine->track_count, engine->race_count);
    out_add(out, buffer);
    for (int i = 0; i < engine->car_count; i += 1) {
        const Car *car = &engine->cars[i];
        snprintf(buffer, sizeof(buffer), "CAR %s %lld %lld %lld races=%lld best=%lld wear=%lld",
                 car->id, car->top, car->accel, car->handling, car->races, car->best, car->wear);
        out_add(out, buffer);
    }
    for (int i = 0; i < engine->track_count; i += 1) {
        const Track *track = &engine->tracks[i];
        snprintf(buffer, sizeof(buffer), "TRACK %s %lld %lld runs=%lld",
                 track->id, track->length, track->corners, track->runs);
        out_add(out, buffer);
    }
    return CMD_OK;
}
