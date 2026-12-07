#include "common.h"

int64_t srch_laps_of(const Car *car)
{
    return car->dist / TRACK_LEN;
}

static int before_total(const Car *left, const Car *right)
{
    int left_finished = left->status == CAR_FINISHED ? 0 : 1;
    int right_finished = right->status == CAR_FINISHED ? 0 : 1;
    if (left_finished != right_finished) {
        return left_finished < right_finished;
    }
    if (left_finished == 0) {
        if (left->finish_tick != right->finish_tick) {
            return left->finish_tick < right->finish_tick;
        }
        if (left->finish_seq != right->finish_seq) {
            return left->finish_seq < right->finish_seq;
        }
    }
    if (left->dist != right->dist) {
        return left->dist > right->dist;
    }
    return strcmp(left->car_id, right->car_id) < 0;
}

static int before_by_mode(const Car *left, const Car *right, const char *mode)
{
    if (strcmp(mode, "energy") == 0) {
        if (left->energy != right->energy) {
            return left->energy > right->energy;
        }
        if (left->dist != right->dist) {
            return left->dist > right->dist;
        }
        return strcmp(left->car_id, right->car_id) < 0;
    }
    if (strcmp(mode, "laps") == 0) {
        int64_t left_laps = srch_laps_of(left);
        int64_t right_laps = srch_laps_of(right);
        if (left_laps != right_laps) {
            return left_laps > right_laps;
        }
        if (left->dist != right->dist) {
            return left->dist > right->dist;
        }
        return strcmp(left->car_id, right->car_id) < 0;
    }
    if (strcmp(mode, "name") == 0) {
        int names = strcmp(left->name, right->name);
        if (names != 0) {
            return names < 0;
        }
        return strcmp(left->car_id, right->car_id) < 0;
    }
    return before_total(left, right);
}

int srch_filter(const Car **cars, int count, const char *status,
                int64_t min_energy, const Car **out, int capacity)
{
    int index;
    int chosen = 0;
    for (index = 0; index < count; index++) {
        if (status != NULL &&
            strcmp(dom_status_name(cars[index]->status), status) != 0) {
            continue;
        }
        if (cars[index]->energy < min_energy) {
            continue;
        }
        if (chosen < capacity) {
            out[chosen] = cars[index];
        }
        chosen++;
    }
    return chosen > capacity ? capacity : chosen;
}

void srch_sort(const Car **cars, int count, const char *mode)
{
    int index;
    for (index = 1; index < count; index++) {
        const Car *held = cars[index];
        int position = index - 1;
        while (position >= 0 &&
               !before_by_mode(cars[position], held, mode)) {
            cars[position + 1] = cars[position];
            position--;
        }
        cars[position + 1] = held;
    }
}

int srch_leaderboard(const Car **cars, int count, const char *status,
                     int64_t min_energy, const char *mode, const Car **out,
                     int top_k)
{
    const Car *filtered[MAX_CARS];
    int chosen = srch_filter(cars, count, status, min_energy, filtered,
                             MAX_CARS);
    int shown = chosen < top_k ? chosen : top_k;
    int index;
    srch_sort(filtered, chosen, mode);
    for (index = 0; index < shown; index++) {
        out[index] = filtered[index];
    }
    return shown;
}
