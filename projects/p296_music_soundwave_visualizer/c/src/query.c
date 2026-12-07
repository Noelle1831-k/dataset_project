#include "app.h"

static int sign_of(int value) {
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

static void sort_samples(int *values, int count) {
    for (int index = 1; index < count; index += 1) {
        int key = values[index];
        int hole = index;
        while (hole > 0 && values[hole - 1] > key) {
            values[hole] = values[hole - 1];
            hole -= 1;
        }
        values[hole] = key;
    }
}

void compute_metrics(const Track *track, Metrics *metrics) {
    metrics->count = track->count;
    metrics->peak = 0;
    metrics->energy = 0;
    metrics->mean = 0;
    metrics->rms = 0;
    metrics->zcr = 0;
    metrics->crest = 0;
    metrics->median = 0;
    if (metrics->count == 0) {
        return;
    }
    long long total = 0;
    for (int index = 0; index < track->count; index += 1) {
        int value = track->samples[index];
        int magnitude = value >= 0 ? value : -value;
        if (magnitude > metrics->peak) {
            metrics->peak = magnitude;
        }
        metrics->energy += (long long)value * value;
        total += value;
    }
    metrics->mean = trunc_div((int)total, metrics->count);
    metrics->rms = (int)isqrt_ll(metrics->energy / metrics->count);
    int prev = 0;
    for (int index = 0; index < track->count; index += 1) {
        int current = sign_of(track->samples[index]);
        if (current != 0 && prev != 0 && current != prev) {
            metrics->zcr += 1;
        }
        if (current != 0) {
            prev = current;
        }
    }
    int ordered[MAX_SAMPLES];
    for (int index = 0; index < metrics->count; index += 1) {
        ordered[index] = track->samples[index];
    }
    sort_samples(ordered, metrics->count);
    if (metrics->count % 2 == 1) {
        metrics->median = ordered[metrics->count / 2];
    } else {
        int left = ordered[metrics->count / 2 - 1];
        int right = ordered[metrics->count / 2];
        metrics->median = trunc_div(left + right, 2);
    }
    if (metrics->rms != 0) {
        metrics->crest = trunc_div(metrics->peak * 1000, metrics->rms);
    }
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
    return (char)(base - 'A' + 'a');
}

void render_wave(const Track *track, char *out) {
    int count = track->count;
    if (count == 0) {
        strcpy(out, "-");
        return;
    }
    int width = (count * 100) / track->zoom;
    if (width < 1) {
        width = 1;
    }
    if (width > 64) {
        width = 64;
    }
    int span = (count * 100) / track->zoom;
    if (span < width) {
        span = width;
    }
    int start = track->pan;
    if (start > count - width) {
        start = count - width;
    }
    if (start < 0) {
        start = 0;
    }
    if (start + span > count) {
        span = count - start;
    }
    int flip = track->rot > 90 || track->rot < -90;
    int used = 0;
    for (int col = 0; col < width; col += 1) {
        int low = (span * col) / width;
        int high = (span * (col + 1)) / width;
        if (high <= low) {
            high = low + 1;
        }
        int total = 0;
        for (int index = low; index < high; index += 1) {
            total += track->samples[start + index];
        }
        int avg = trunc_div(total, high - low);
        if (flip) {
            avg = -avg;
        }
        out[used] = wave_char(avg);
        used += 1;
    }
    out[used] = '\0';
}
