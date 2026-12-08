#include "common.hpp"
using namespace std;
using namespace engine;

const vector<string> &engine::qualities() {
    static const vector<string> choices = {"maj", "min", "dim", "aug", "sus"};
    return choices;
}

i64 engine::quality_bonus(const string &quality) {
    if (quality == "maj") {
        return 8;
    } else if (quality == "min") {
        return 6;
    } else if (quality == "dim") {
        return 3;
    } else if (quality == "aug") {
        return 4;
    }
    return 5;
}

Loop engine::create_loop(const string &id, int tempo, int key) {
    Loop loop;
    loop.id = id;
    loop.tempo = tempo;
    loop.key = key;
    return loop;
}

Chord engine::create_chord(int degree, const string &quality, int beats) {
    Chord chord;
    chord.degree = degree;
    chord.quality = quality;
    chord.beats = beats;
    return chord;
}

i64 engine::chord_points(const Chord &chord) {
    return static_cast<i64>(chord.beats) * 10 + quality_bonus(chord.quality)
        + chord.degree % 3;
}

i64 engine::loop_score(const Loop &loop) {
    i64 total = 0;
    for (const auto &entry : loop.chords) {
        total += chord_points(entry.second);
    }
    return total + loop.tempo / 10 + loop.key;
}

map<string, int> engine::quality_counts(const Loop &loop) {
    map<string, int> counts;
    for (const string &quality : qualities()) {
        counts[quality] = 0;
    }
    for (const auto &entry : loop.chords) {
        counts[entry.second.quality] += 1;
    }
    return counts;
}

bool engine::is_dense(const Loop &loop) {
    int beats = 0;
    int augmented = 0;
    for (const auto &entry : loop.chords) {
        beats += entry.second.beats;
        if (entry.second.quality == "aug") {
            augmented += 1;
        }
    }
    return beats > 32 || augmented > 1;
}

string engine::event_line(const string &loop_id, int slot, const Chord &chord) {
    ostringstream out;
    out << "EVENT " << loop_id << ' ' << slot << " degree=" << chord.degree
        << " quality=" << chord.quality << " beats=" << chord.beats;
    return out.str();
}
