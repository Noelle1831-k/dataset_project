#include "app.h"

int clamp_pixel(long long value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return (int)value;
}

long long trunc_div(long long value, long long denom) {
    if (denom <= 0) {
        return 0;
    }
    if (value >= 0) {
        return value / denom;
    }
    return -((-value) / denom);
}

long long grid_checksum(const int *grid, int count) {
    long long digest = 0;
    int index = 0;
    while (index < count) {
        digest = (digest * 131 + grid[index]) % CHECKSUM_MOD;
        index += 1;
    }
    return digest;
}

long long grid_sum(const int *grid, int count) {
    long long total = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        total += grid[index];
    }
    return total;
}

Metrics grid_metrics(const int *grid, int count) {
    Metrics metrics;
    metrics.checksum = 0;
    metrics.mean = 0;
    metrics.min_value = 0;
    metrics.max_value = 0;
    metrics.median = 0;
    if (count <= 0) {
        return metrics;
    }
    int buckets[256];
    int slot = 0;
    while (slot < 256) {
        buckets[slot] = 0;
        slot += 1;
    }
    long long total = 0;
    int low = 255;
    int high = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        int value = grid[index];
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
        buckets[value] += 1;
    }
    int target = (count - 1) / 2;
    int running = 0;
    int median = 0;
    slot = 0;
    while (slot < 256) {
        running += buckets[slot];
        if (running > target) {
            median = slot;
            break;
        }
        slot += 1;
    }
    metrics.checksum = grid_checksum(grid, count);
    metrics.mean = (int)(total / count);
    metrics.min_value = low;
    metrics.max_value = high;
    metrics.median = median;
    return metrics;
}

long long sum_of_means(const State *state) {
    long long total = 0;
    int index = 0;
    while (index < state->image_count) {
        Metrics metrics = grid_metrics(state->images[index].grid,
                                       state->images[index].w * state->images[index].h);
        total += metrics.mean;
        index += 1;
    }
    return total;
}
