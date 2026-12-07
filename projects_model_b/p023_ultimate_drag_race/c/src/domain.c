#include "common.h"

void dom_classify(int64_t accel, int64_t top, int64_t grip, char *out, size_t out_size) {
    const char *name = "STREET";
    if (accel >= 80 && top >= 300) {
        name = "TOP_FUEL";
    } else if (grip >= 80) {
        name = "GRIP";
    }
    if (out_size > 0) {
        snprintf(out, out_size, "%s", name);
    }
}

int64_t dom_score_for(int64_t track, int64_t ticks) {
    if (ticks <= 0) {
        return 0;
    }
    return track * 10000 / ticks;
}

void dom_simulate(const Racer *racer, int64_t track, int64_t *ticks, int64_t *distance) {
    int64_t step = racer->accel + racer->grip / 4;
    int64_t cap = racer->top + 40;
    int64_t boost = racer->nitro * 30;
    int64_t speed = 0;
    int64_t travelled = 0;
    int64_t elapsed = 0;
    while (travelled < track && elapsed < DRC_TICK_LIMIT) {
        elapsed += 1;
        if (cap + boost < speed + step) {
            speed = cap + boost;
        } else {
            speed = speed + step;
        }
        travelled += speed;
    }
    *ticks = elapsed;
    *distance = travelled;
}

void dom_register_run(Racer *racer, int64_t track, int64_t *ticks, int64_t *score) {
    int64_t elapsed = 0;
    int64_t travelled = 0;
    int64_t points;
    dom_simulate(racer, track, &elapsed, &travelled);
    points = dom_score_for(track, elapsed);
    if (racer->run_count >= DRC_MAX_RUNS) {
        int index;
        for (index = 1; index < racer->run_count; index += 1) {
            racer->runs[index - 1] = racer->runs[index];
        }
        racer->run_count -= 1;
    }
    racer->runs[racer->run_count] = elapsed;
    racer->run_count += 1;
    racer->total_runs += 1;
    if (racer->best < 0 || elapsed < racer->best) {
        racer->best = elapsed;
        racer->best_score = points;
    }
    *ticks = elapsed;
    *score = points;
}
