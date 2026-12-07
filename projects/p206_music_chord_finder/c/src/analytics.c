#include "app.h"

static int root_counts(const Song *song, int *counts) {
    for (int i = 0; i < 12; ++i) {
        counts[i] = 0;
    }
    for (int i = 0; i < song->chord_count; ++i) {
        counts[song->chords[i].root] += 1;
    }
    return song->chord_count;
}

static int most_common_root(const Song *song) {
    int counts[12];
    root_counts(song, counts);
    int best_root = -1;
    int best_count = 0;
    for (int root = 0; root < 12; ++root) {
        if (counts[root] > best_count) {
            best_count = counts[root];
            best_root = root;
        }
    }
    return best_root;
}

void cmd_stats(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 1) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    Song *song = find_song(store, args[0]);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    int count = song->chord_count;
    int beats = total_beats(song);
    int roots = distinct_root_count(song);
    int major = 0;
    int minor = 0;
    for (int i = 0; i < count; ++i) {
        const char *quality = song->chords[i].quality;
        if (strcmp(quality, "maj") == 0 || strcmp(quality, "maj7") == 0) {
            major += 1;
        } else if (strcmp(quality, "min") == 0 || strcmp(quality, "min7") == 0) {
            minor += 1;
        }
    }
    int mean_beats = count > 0 ? beats / count : 0;
    int common = most_common_root(song);
    snprintf(out, outsz,
        "STATS %s key=%d tempo=%d chords=%d beats=%d roots=%d major=%d "
        "minor=%d avg=%d common=%d", args[0], song->key, song->tempo,
        count, beats, roots, major, minor, mean_beats, common);
}
