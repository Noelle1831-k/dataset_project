#include "app.h"

static const int WEATHER_FACTORS[3] = {10000, 7800, 5200};
static const int MODE_PENALTY[3] = {2, 0, 5};
static const int TRACK_PENALTY[4] = {0, 3, 0, 1};
static const int TRACK_GRIP_LOSS[4] = {0, 0, 500, 0};

long long analytics_simulate(int hp, int mass, int grip, int mode, int tuned,
                             int track, int ticks, int laps, int weather) {
    int grip_value = grip - TRACK_GRIP_LOSS[track];
    if (grip_value < 0) {
        grip_value = 0;
    }
    long long base = ((long long)hp * 1000) / mass;
    long long grip_speed = (base * grip_value) / 10000;
    long long eff = (grip_speed * WEATHER_FACTORS[weather]) / 10000;
    long long tick_gain = (eff * 3) / 10 + (long long)tuned * 7;
    int penalty = MODE_PENALTY[mode] + TRACK_PENALTY[track];
    long long distance = 0;
    int tick = 0;
    while (tick < ticks) {
        long long net = tick_gain - penalty;
        if (net < 0) {
            net = 0;
        }
        distance += net;
        tick += 1;
    }
    return distance * laps;
}

long long analytics_score(long long total, int mass) {
    return (total * 1000) / (long long)(mass + 100);
}

int analytics_weather_for(const State *state, int track) {
    if (state->overrides[track] >= 0) {
        return state->overrides[track];
    }
    return state->weather;
}

const Race *analytics_best_race(const State *state, const char *cid) {
    const Race *best = NULL;
    for (int i = 0; i < state->race_count; i += 1) {
        const Race *race = &state->races[i];
        if (strcmp(race->cid, cid) != 0) {
            continue;
        }
        if (best == NULL || race->total > best->total) {
            best = race;
        } else if (race->total == best->total && race->rid < best->rid) {
            best = race;
        }
    }
    return best;
}

long long analytics_best_score(const State *state) {
    long long best = -1;
    for (int i = 0; i < state->race_count; i += 1) {
        const Race *race = &state->races[i];
        const Car *car = state_peek_car(state, race->cid);
        if (car == NULL) {
            continue;
        }
        long long value = analytics_score(race->total, car->mass);
        if (value > best) {
            best = value;
        }
    }
    if (best < 0) {
        return 0;
    }
    return best;
}

void analytics_stats(const State *state, char *args[], int argc) {
    if (argc == 0) {
        long long total = 0;
        for (int i = 0; i < state->race_count; i += 1) {
            total += state->races[i].total;
        }
        long long avg = state->race_count > 0 ? total / state->race_count : 0;
        printf("STATS cars=%d races=%d total=%lld avg=%lld best=%lld\n",
               state->car_count, state->race_count, total, avg, analytics_best_score(state));
        return;
    }
    if (argc != 1) {
        print_err("ARGS");
        return;
    }
    const Car *car = state_peek_car(state, args[0]);
    if (car == NULL) {
        print_err("NO_CAR");
        return;
    }
    long long total = 0;
    long long best = 0;
    int count = 0;
    for (int i = 0; i < state->race_count; i += 1) {
        const Race *race = &state->races[i];
        if (strcmp(race->cid, car->cid) != 0) {
            continue;
        }
        count += 1;
        total += race->total;
        if (race->total > best) {
            best = race->total;
        }
    }
    long long avg = count > 0 ? total / count : 0;
    printf("STATS %s races=%d total=%lld avg=%lld best=%lld\n", car->cid, count, total, avg, best);
}
