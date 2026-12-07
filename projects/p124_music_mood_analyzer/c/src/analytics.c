#include "app.h"

void compute_stats(const Track *tracks, int n, Stats *out) {
    memset(out, 0, sizeof(Stats));
    out->count = n;
    if (n == 0) {
        return;
    }
    out->maximum = tracks[0].score;
    out->minimum = tracks[0].score;
    int index = 0;
    while (index < n) {
        const Track *track = &tracks[index];
        out->total += (long long)track->score;
        if (track->score > out->maximum) {
            out->maximum = track->score;
        }
        if (track->score < out->minimum) {
            out->minimum = track->score;
        }
        index += 1;
    }
    out->mean = (int)(out->total / (long long)n);
    out->euphoric = count_mood(tracks, n, "euphoric");
    out->calm = count_mood(tracks, n, "calm");
    out->energetic = count_mood(tracks, n, "energetic");
}

void format_stats(const Stats *stats, char *out) {
    snprintf(out, 160, "OK STAT %d %d %d %d %d %d %d", stats->count, stats->mean,
             stats->maximum, stats->minimum, stats->euphoric, stats->calm,
             stats->energetic);
}

int stats_spread(const Stats *stats) {
    if (stats->count == 0) {
        return 0;
    }
    if (stats->maximum < stats->minimum) {
        return 0;
    }
    return stats->maximum - stats->minimum;
}

const char *dominant_mood(const Stats *stats) {
    if (stats->count == 0) {
        return "-";
    }
    if (stats->euphoric >= stats->calm && stats->euphoric >= stats->energetic) {
        return "euphoric";
    }
    if (stats->calm >= stats->energetic) {
        return "calm";
    }
    return "energetic";
}
