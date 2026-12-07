#include "app.hpp"

#include <algorithm>

static int template_tones(const std::string &quality, int *tones) {
    if (quality == "maj") {
        tones[0] = 0; tones[1] = 4; tones[2] = 7;
        return 3;
    }
    if (quality == "min") {
        tones[0] = 0; tones[1] = 3; tones[2] = 7;
        return 3;
    }
    if (quality == "dim") {
        tones[0] = 0; tones[1] = 3; tones[2] = 6;
        return 3;
    }
    if (quality == "aug") {
        tones[0] = 0; tones[1] = 4; tones[2] = 8;
        return 3;
    }
    if (quality == "sus4") {
        tones[0] = 0; tones[1] = 5; tones[2] = 7;
        return 3;
    }
    if (quality == "dom7") {
        tones[0] = 0; tones[1] = 4; tones[2] = 7; tones[3] = 10;
        return 4;
    }
    if (quality == "min7") {
        tones[0] = 0; tones[1] = 3; tones[2] = 7; tones[3] = 10;
        return 4;
    }
    tones[0] = 0; tones[1] = 4; tones[2] = 7; tones[3] = 11;
    return 4;
}

Candidate score_candidate(int root, const std::string &quality,
    const std::vector<int> &pitches, int key) {
    int tones[4] = {0, 0, 0, 0};
    int tone_count = template_tones(quality, tones);
    int absolute[4] = {0, 0, 0, 0};
    for (int i = 0; i < tone_count; ++i) {
        absolute[i] = (root + tones[i]) % 12;
    }
    int matched = 0;
    for (std::size_t i = 0; i < pitches.size(); ++i) {
        for (int j = 0; j < tone_count; ++j) {
            if (pitches[i] == absolute[j]) {
                matched += 1;
                break;
            }
        }
    }
    int missing = tone_count - matched;
    int extra = static_cast<int>(pitches.size()) - matched;
    Candidate row;
    row.root = root;
    row.quality = quality;
    row.score = matched * 100 - missing * 35 - extra * 20;
    row.matched = matched;
    row.missing = missing;
    if (root == key) {
        row.score += 30;
    } else if (root == (key + 7) % 12) {
        row.score += 12;
    }
    return row;
}

std::vector<Candidate> rank_candidates(const std::vector<int> &pitches, int key) {
    std::vector<Candidate> rows;
    for (int root = 0; root < 12; ++root) {
        for (std::size_t q = 0; q < QUALITIES.size(); ++q) {
            rows.push_back(score_candidate(root, QUALITIES[q], pitches, key));
        }
    }
    std::sort(rows.begin(), rows.end(),
        [key](const Candidate &a, const Candidate &b) {
            if (a.score != b.score) {
                return a.score > b.score;
            }
            if (a.missing != b.missing) {
                return a.missing < b.missing;
            }
            int da = a.root >= key ? a.root - key : key - a.root;
            int db = b.root >= key ? b.root - key : key - b.root;
            if (da != db) {
                return da < db;
            }
            if (a.root != b.root) {
                return a.root < b.root;
            }
            return quality_index(a.quality) < quality_index(b.quality);
        });
    return rows;
}

std::vector<ChordRow> ordered_chords(const Song &song) {
    std::vector<ChordRow> rows;
    for (std::size_t i = 0; i < song.chords.size(); ++i) {
        ChordRow row;
        row.position = static_cast<int>(i) + 1;
        row.start = chord_start(song, row.position);
        row.chord = song.chords[i];
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(),
        [](const ChordRow &a, const ChordRow &b) {
            if (a.start != b.start) {
                return a.start < b.start;
            }
            if (a.chord.root != b.chord.root) {
                return a.chord.root < b.chord.root;
            }
            if (a.chord.quality != b.chord.quality) {
                return quality_index(a.chord.quality) < quality_index(b.chord.quality);
            }
            return a.position < b.position;
        });
    return rows;
}

std::string cmd_detect(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &song_id = args[0];
    if (!is_identifier(song_id)) {
        return "ERR ID";
    }
    std::vector<int> pitches;
    if (!parse_pitch_classes(args[1], pitches)) {
        return "ERR PCS";
    }
    Song *song = find_song(store, song_id);
    if (song == nullptr) {
        return "ERR NO_SONG";
    }
    std::vector<Candidate> rows = rank_candidates(pitches, song->key);
    std::string result;
    for (int i = 0; i < 3; ++i) {
        const Candidate &row = rows[static_cast<std::size_t>(i)];
        result += (i == 0 ? "BEST " : "ALT ") + std::to_string(row.root) + " "
            + row.quality + " " + std::to_string(row.score) + " "
            + std::to_string(row.matched) + "\n";
    }
    result += "DETECT_END";
    return result;
}
