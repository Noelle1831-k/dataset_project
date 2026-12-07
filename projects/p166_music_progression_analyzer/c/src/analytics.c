#include "app.h"

Metrics compute_metrics(const Track *track) {
    Metrics metrics;
    int seen[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int i = 0;
    while (i < track->len) {
        seen[track->chords[i].pc] = 1;
        i += 1;
    }
    metrics.distinct = 0;
    i = 0;
    while (i < 12) {
        metrics.distinct += seen[i];
        i += 1;
    }
    metrics.motion = 0;
    i = 0;
    while (i + 1 < track->len) {
        int pos_a = (track->chords[i].pc * 7) % 12;
        int pos_b = (track->chords[i + 1].pc * 7) % 12;
        int step = pos_b - pos_a;
        if (step < 0) {
            step = -step;
        }
        if (step > 6) {
            step = 12 - step;
        }
        metrics.motion += step;
        i += 1;
    }
    metrics.tension = 0;
    i = 0;
    while (i < track->len) {
        metrics.tension += chord_tension(track->chords[i].pc, track->chords[i].qual,
                                         track->root, track->mode);
        i += 1;
    }
    metrics.cadence = 0;
    i = 0;
    while (i + 1 < track->len) {
        int delta = (track->chords[i + 1].pc - track->chords[i].pc + 12) % 12;
        if (delta == 5 && track->chords[i + 1].pc == track->root) {
            metrics.cadence += 1;
        }
        i += 1;
    }
    metrics.complexity = track->len * 3 + metrics.distinct * 2 + metrics.motion +
                         metrics.tension * 2 + metrics.cadence * 5;
    return metrics;
}

void analyze_track(const Track *track) {
    Metrics metrics = compute_metrics(track);
    char key[4];
    note_name(track->root, key);
    printf("TRACK %s %s %s %d %d\n", track->tid, key, track->mode, track->tempo, track->len);
    printf("METRICS %d %d %d %d %d\n", metrics.distinct, metrics.motion, metrics.tension,
           metrics.cadence, metrics.complexity);
    chord_rows(track, 0, -1);
    Pattern pattern = interval_pattern(track->chords, track->len);
    printf("PATTERN %d %d-%d\n", pattern.count, pattern.first, pattern.second);
    printf("END\n");
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void analyze_all(Store *store) {
    Track *tracks[MAX_TRACKS];
    int track_count = 0;
    int i = 0;
    while (i < store->order_count) {
        Track *track = store_get(store, store->order[i]);
        if (track != NULL) {
            tracks[track_count] = track;
            track_count += 1;
        }
        i += 1;
    }
    int qual_counts[7] = {0, 0, 0, 0, 0, 0, 0};
    int root_counts[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int root_set[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int scores[MAX_TRACKS];
    int total_chords = 0;
    int total_tension = 0;
    int total_complexity = 0;
    int t = 0;
    while (t < track_count) {
        Track *track = tracks[t];
        i = 0;
        while (i < track->len) {
            Chord chord = track->chords[i];
            qual_counts[chord.qual] += 1;
            root_counts[chord.pc] += 1;
            root_set[chord.pc] = 1;
            total_chords += 1;
            total_tension += chord_tension(chord.pc, chord.qual, track->root, track->mode);
            i += 1;
        }
        Metrics metrics = compute_metrics(track);
        total_complexity += metrics.complexity;
        scores[t] = metrics.complexity;
        t += 1;
    }
    int mean = 0;
    int median = 0;
    int distinct_roots = 0;
    i = 0;
    while (i < 12) {
        distinct_roots += root_set[i];
        i += 1;
    }
    if (track_count > 0) {
        mean = total_complexity / track_count;
        qsort(scores, (size_t)track_count, sizeof(int), compare_ints);
        median = scores[(track_count - 1) / 2];
    }
    printf("STATS %d %d %d %d %d %d\n", track_count, total_chords, mean, median,
           distinct_roots, total_tension);
    printf("QUAL");
    i = 0;
    while (i < 7) {
        printf(" %d", qual_counts[i]);
        i += 1;
    }
    printf("\nROOT");
    i = 0;
    while (i < 12) {
        printf(" %d", root_counts[i]);
        i += 1;
    }
    printf("\nEND\n");
}
