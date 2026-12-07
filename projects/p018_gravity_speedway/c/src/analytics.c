#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int lower_median(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int keys[MAX_VEHICLES];
    for (int i = 0; i < count; ++i) {
        keys[i] = values[i];
    }
    for (int i = 1; i < count; ++i) {
        int key = keys[i];
        int j = i - 1;
        while (j >= 0 && keys[j] > key) {
            keys[j + 1] = keys[j];
            j -= 1;
        }
        keys[j + 1] = key;
    }
    return keys[(count - 1) / 2];
}

int mean_of(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int finished_count(const RaceState *state) {
    int count = 0;
    for (int i = 0; i < state->vehicle_count; ++i) {
        if (strcmp(state->vehicles[i].status, "FINISHED") == 0) {
            count += 1;
        }
    }
    return count;
}

void apply_stats(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    (void)tokens;
    if (!arity_ok(count, 0)) {
        push_line(out, "ERR ARGS");
        return;
    }
    int total = state->vehicle_count;
    int sum_pos = 0;
    int sum_speed = 0;
    int sum_energy = 0;
    int positions[MAX_VEHICLES];
    for (int i = 0; i < total; ++i) {
        const Vehicle *veh = &state->vehicles[i];
        sum_pos += veh->pos;
        sum_speed += veh->speed;
        sum_energy += veh->energy;
        positions[i] = veh->pos;
    }
    int mean_speed = mean_of(sum_speed, total);
    int median_pos = lower_median(positions, total);
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "STATS %d %d %d %d %s %d %d %d %d", total, sum_pos,
             mean_speed, median_pos, leader_id(state), finished_count(state), sum_energy,
             state->hazard_count, state->tick);
    push_line(out, buf);
}
