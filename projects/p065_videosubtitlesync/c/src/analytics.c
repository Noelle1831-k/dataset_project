#include "app.h"

long long total_timeline(Store *store) {
    long long acc = 0;
    for (int i = 0; i < store->count; i += 1) {
        Track *track = &store->tracks[i];
        if (track->state != ACTIVE) {
            continue;
        }
        for (int j = 0; j < track->cue_count; j += 1) {
            acc += effective_duration(track, &track->cues[j]);
        }
    }
    return acc;
}

static void report_stats(const Track *track) {
    int count = track->cue_count;
    if (count == 0) {
        printf("STATS 0 0 0 0 0\n");
        return;
    }
    long long total_start = 0;
    long long total_dur = 0;
    long long min_start = effective_start(track, &track->cues[0]);
    long long max_end = effective_end(track, &track->cues[0]);
    for (int i = 0; i < count; i += 1) {
        long long es = effective_start(track, &track->cues[i]);
        long long ee = effective_end(track, &track->cues[i]);
        total_start += es;
        total_dur += effective_duration(track, &track->cues[i]);
        if (es < min_start) {
            min_start = es;
        }
        if (ee > max_end) {
            max_end = ee;
        }
    }
    long long mean_start = total_start / (long long)count;
    long long mean_dur = total_dur / (long long)count;
    long long threshold = mean_dur * 2;
    long long outliers = 0;
    for (int i = 0; i < count; i += 1) {
        if (effective_duration(track, &track->cues[i]) > threshold) {
            outliers += 1;
        }
    }
    printf("STATS %d %lld %lld %lld %lld\n", count, min_start, max_end, mean_start, outliers);
}

void cmd_stats(Store *store, TokenList *args) {
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    report_stats(track);
}
