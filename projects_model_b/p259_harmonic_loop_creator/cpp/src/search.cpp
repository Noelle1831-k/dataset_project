#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::filter_events(const Registry &registry, const string &quality,
                                     int min_beats, int max_beats) {
    vector<string> lines;
    for (const Loop *loop : registry.all_loops()) {
        for (const auto &entry : loop->chords) {
            const Chord &chord = entry.second;
            if (chord.quality == quality && chord.beats >= min_beats
                && chord.beats <= max_beats) {
                lines.push_back(event_line(loop->id, entry.first, chord));
            }
        }
    }
    if (lines.empty()) {
        lines.push_back("NONE");
    }
    return lines;
}

vector<string> engine::leaderboard(const Registry &registry, int limit) {
    vector<const Loop *> eligible;
    for (const Loop *loop : registry.all_loops()) {
        if (!loop->chords.empty()) {
            eligible.push_back(loop);
        }
    }
    sort(eligible.begin(), eligible.end(), [](const Loop *left, const Loop *right) {
        i64 left_score = loop_score(*left);
        i64 right_score = loop_score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->id < right->id;
    });
    vector<string> lines;
    int shown = min(limit, static_cast<int>(eligible.size()));
    for (int index = 0; index < shown; ++index) {
        const Loop *loop = eligible[static_cast<size_t>(index)];
        int beats = 0;
        for (const auto &entry : loop->chords) {
            beats += entry.second.beats;
        }
        ostringstream out;
        out << "RANK " << index + 1 << ' ' << loop->id << " score="
            << loop_score(*loop) << " chords=" << loop->chords.size()
            << " beats=" << beats;
        lines.push_back(out.str());
    }
    if (lines.empty()) {
        lines.push_back("NONE");
    }
    return lines;
}
