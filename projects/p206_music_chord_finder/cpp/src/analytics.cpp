#include "app.hpp"

#include <string>

static int root_counts(const Song &song, int *counts) {
    for (int i = 0; i < 12; ++i) {
        counts[i] = 0;
    }
    for (std::size_t i = 0; i < song.chords.size(); ++i) {
        counts[song.chords[i].root] += 1;
    }
    return static_cast<int>(song.chords.size());
}

static int most_common_root(const Song &song) {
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

std::string cmd_stats(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    Song *song = find_song(store, song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    int count = static_cast<int>(song->chords.size());
    int beats = total_beats(*song);
    int roots = distinct_root_count(*song);
    int major = 0;
    int minor = 0;
    for (std::size_t i = 0; i < song->chords.size(); ++i) {
        const std::string &quality = song->chords[i].quality;
        if (quality == "maj" || quality == "maj7") {
            major += 1;
        } else if (quality == "min" || quality == "min7") {
            minor += 1;
        }
    }
    int mean_beats = count > 0 ? beats / count : 0;
    int common = most_common_root(*song);
    return "STATS " + song_id + " key=" + std::to_string(song->key)
        + " tempo=" + std::to_string(song->tempo)
        + " chords=" + std::to_string(count)
        + " beats=" + std::to_string(beats)
        + " roots=" + std::to_string(roots)
        + " major=" + std::to_string(major)
        + " minor=" + std::to_string(minor)
        + " avg=" + std::to_string(mean_beats)
        + " common=" + std::to_string(common);
}
