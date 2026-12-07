#include "app.hpp"

int clamp_pixel(long long value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return static_cast<int>(value);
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

long long grid_checksum(const std::vector<int> &grid) {
    long long digest = 0;
    for (std::size_t index = 0; index < grid.size(); index += 1) {
        digest = (digest * 131 + grid[index]) % CHECKSUM_MOD;
    }
    return digest;
}

long long grid_sum(const std::vector<int> &grid) {
    long long total = 0;
    for (std::size_t index = 0; index < grid.size(); index += 1) {
        total += grid[index];
    }
    return total;
}

Metrics grid_metrics(const std::vector<int> &grid) {
    Metrics metrics;
    metrics.checksum = 0;
    metrics.mean = 0;
    metrics.min_value = 0;
    metrics.max_value = 0;
    metrics.median = 0;
    std::size_t count = grid.size();
    if (count == 0) {
        return metrics;
    }
    long long total = 0;
    int low = 255;
    int high = 0;
    for (std::size_t index = 0; index < count; index += 1) {
        int value = grid[index];
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    std::vector<int> ordered = grid;
    std::sort(ordered.begin(), ordered.end());
    metrics.checksum = grid_checksum(grid);
    metrics.mean = static_cast<int>(total / static_cast<long long>(count));
    metrics.min_value = low;
    metrics.max_value = high;
    metrics.median = ordered[(count - 1) / 2];
    return metrics;
}

long long sum_of_means(const State &state) {
    long long total = 0;
    for (std::size_t index = 0; index < state.images.size(); index += 1) {
        Metrics metrics = grid_metrics(state.images[index].grid);
        total += metrics.mean;
    }
    return total;
}
