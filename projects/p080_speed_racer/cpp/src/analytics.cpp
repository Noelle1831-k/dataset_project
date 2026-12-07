#include "app.hpp"

static const int WEATHER_FACTORS[3] = {10000, 7800, 5200};
static const int MODE_PENALTY[3] = {2, 0, 5};
static const int TRACK_PENALTY[4] = {0, 3, 0, 1};
static const int TRACK_GRIP_LOSS[4] = {0, 0, 500, 0};

long long simulate(int hp, int mass, int grip, int mode, int tuned,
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

long long race_score(long long total, int mass) {
    return (total * 1000) / (mass + 100);
}

int weather_for(const State &state, int track) {
    if (state.overrides[track] >= 0) {
        return state.overrides[track];
    }
    return state.weather;
}

long long score_of_race(const State &state, const Race &race) {
    const Car *car = state.find_car(race.cid);
    if (car == NULL) {
        return 0;
    }
    return race_score(race.total, car->mass);
}

const Race *best_race(const State &state, const std::string &cid) {
    const Race *best = NULL;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        const Race &race = state.races[i];
        if (race.cid != cid) {
            continue;
        }
        if (best == NULL || race.total > best->total) {
            best = &race;
        } else if (race.total == best->total && race.rid < best->rid) {
            best = &race;
        }
    }
    return best;
}

long long best_score(const State &state) {
    long long best = -1;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        long long value = score_of_race(state, state.races[i]);
        if (value > best) {
            best = value;
        }
    }
    return best > 0 ? best : 0;
}

GlobalStats global_stats(const State &state) {
    GlobalStats stats;
    stats.cars = (int)state.cars.size();
    stats.count = (int)state.races.size();
    stats.total = 0;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        stats.total += state.races[i].total;
    }
    stats.avg = stats.count > 0 ? stats.total / stats.count : 0;
    stats.best = best_score(state);
    return stats;
}

CarStats car_stats(const State &state, const std::string &cid) {
    CarStats stats;
    stats.count = 0;
    stats.total = 0;
    stats.best = 0;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        const Race &race = state.races[i];
        if (race.cid != cid) {
            continue;
        }
        stats.count += 1;
        stats.total += race.total;
        if (race.total > stats.best) {
            stats.best = race.total;
        }
    }
    stats.avg = stats.count > 0 ? stats.total / stats.count : 0;
    return stats;
}
