#include "app.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return (left > right) - (left < right);
}

static int median_value(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int ordered[MAX_HITS];
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_ints);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

Stats compute_stats(const App *app) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.min_step = -1;
    stats.max_step = -1;
    if (app->hit_count == 0) {
        return stats;
    }
    int velocities[MAX_HITS];
    stats.hits = app->hit_count;
    stats.sounds = distinct_sounds(app);
    stats.steps = distinct_steps(app);
    stats.min_step = 63;
    for (int index = 0; index < app->hit_count; index += 1) {
        const Hit *hit = &app->hits[index];
        velocities[index] = hit->vel;
        stats.total_vel += hit->vel;
        if (hit->step < stats.min_step) {
            stats.min_step = hit->step;
        }
        if (hit->step > stats.max_step) {
            stats.max_step = hit->step;
        }
    }
    stats.mean_vel = stats.total_vel / stats.hits;
    stats.median_vel = median_value(velocities, stats.hits);
    stats.density_bp = stats.hits * 10000 / 64;
    return stats;
}

void format_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "S hits=%d sounds=%d steps=%d total_vel=%d mean_vel=%d "
             "median_vel=%d min_step=%d max_step=%d density_bp=%d",
             stats->hits, stats->sounds, stats->steps, stats->total_vel,
             stats->mean_vel, stats->median_vel, stats->min_step,
             stats->max_step, stats->density_bp);
}
