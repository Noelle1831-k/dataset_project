#include "app.hpp"

static int sign_of(int value) {
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

Metrics compute_metrics(const Track &track) {
    Metrics metrics;
    metrics.count = static_cast<int>(track.samples.size());
    metrics.peak = 0;
    metrics.energy = 0;
    metrics.mean = 0;
    metrics.rms = 0;
    metrics.zcr = 0;
    metrics.crest = 0;
    metrics.median = 0;
    if (metrics.count == 0) {
        return metrics;
    }
    long long total = 0;
    for (size_t index = 0; index < track.samples.size(); index += 1) {
        int value = track.samples[index];
        int magnitude = value >= 0 ? value : -value;
        if (magnitude > metrics.peak) {
            metrics.peak = magnitude;
        }
        metrics.energy += static_cast<long long>(value) * value;
        total += value;
    }
    metrics.mean = trunc_div(static_cast<int>(total), metrics.count);
    metrics.rms = static_cast<int>(isqrt_ll(metrics.energy / metrics.count));
    int prev = 0;
    for (size_t index = 0; index < track.samples.size(); index += 1) {
        int sign = sign_of(track.samples[index]);
        if (sign != 0 && prev != 0 && sign != prev) {
            metrics.zcr += 1;
        }
        if (sign != 0) {
            prev = sign;
        }
    }
    std::vector<int> ordered = track.samples;
    std::sort(ordered.begin(), ordered.end());
    if (metrics.count % 2 == 1) {
        metrics.median = ordered[static_cast<size_t>(metrics.count / 2)];
    } else {
        int left = ordered[static_cast<size_t>(metrics.count / 2 - 1)];
        int right = ordered[static_cast<size_t>(metrics.count / 2)];
        metrics.median = trunc_div(left + right, 2);
    }
    if (metrics.rms != 0) {
        metrics.crest = trunc_div(metrics.peak * 1000, metrics.rms);
    }
    return metrics;
}

char wave_char(int value) {
    int magnitude = value >= 0 ? value : -value;
    if (magnitude == 0) {
        return '_';
    }
    char base = 'D';
    if (magnitude < 1500) {
        base = 'A';
    } else if (magnitude < 4000) {
        base = 'B';
    } else if (magnitude < 8000) {
        base = 'C';
    }
    if (value > 0) {
        return base;
    }
    return static_cast<char>(base - 'A' + 'a');
}

std::string render_wave(const Track &track) {
    int count = static_cast<int>(track.samples.size());
    if (count == 0) {
        return "-";
    }
    int width = (count * 100) / track.zoom;
    if (width < 1) {
        width = 1;
    }
    if (width > 64) {
        width = 64;
    }
    int span = (count * 100) / track.zoom;
    if (span < width) {
        span = width;
    }
    int start = track.pan;
    if (start > count - width) {
        start = count - width;
    }
    if (start < 0) {
        start = 0;
    }
    if (start + span > count) {
        span = count - start;
    }
    bool flip = track.rot > 90 || track.rot < -90;
    std::string wave;
    for (int col = 0; col < width; col += 1) {
        int low = (span * col) / width;
        int high = (span * (col + 1)) / width;
        if (high <= low) {
            high = low + 1;
        }
        int total = 0;
        for (int index = low; index < high; index += 1) {
            total += track.samples[static_cast<size_t>(start + index)];
        }
        int avg = trunc_div(total, high - low);
        if (flip) {
            avg = -avg;
        }
        wave.push_back(wave_char(avg));
    }
    return wave;
}
