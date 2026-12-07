#include "app.h"

void show_lines(const Track *track, char *out) {
    Metrics metrics;
    compute_metrics(track, &metrics);
    char head[128];
    char metric[192];
    char wave[WAVE_LEN];
    snprintf(head, sizeof(head), "TRACK %s %s %s rate=%d zoom=%d pan=%d rot=%d",
             track->id, track->title, track->style, track->rate, track->zoom,
             track->pan, track->rot);
    snprintf(metric, sizeof(metric),
             "METRIC count=%d peak=%d energy=%lld mean=%d rms=%d zcr=%d crest=%d median=%d",
             metrics.count, metrics.peak, metrics.energy, metrics.mean,
             metrics.rms, metrics.zcr, metrics.crest, metrics.median);
    render_wave(track, wave);
    snprintf(out, OUT_LEN, "%s\n%s\nWAVE %s %s", head, metric, track->id, wave);
}

void stats_line(const Store *store, char *out) {
    int count = store->count;
    int total_samples = 0;
    long long total_energy = 0;
    int peak = 0;
    for (int index = 0; index < count; index += 1) {
        const Track *track = &store->tracks[index];
        total_samples += track->count;
        total_energy += track_energy(track);
        int current = track_peak(track);
        if (current > peak) {
            peak = current;
        }
    }
    int avg_count = count > 0 ? total_samples / count : 0;
    const Track *best = best_track(store);
    const char *top_id = best != NULL ? best->id : "-";
    snprintf(out, OUT_LEN,
             "STATS tracks=%d samples=%d energy=%lld peak=%d avg_count=%d top=%s",
             count, total_samples, total_energy, peak, avg_count, top_id);
}
