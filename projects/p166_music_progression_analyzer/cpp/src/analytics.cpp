#include "app.hpp"
#include <algorithm>
#include <set>

Metrics computeMetrics(const Track &track) {
    const std::vector<Chord> &chords = track.chords;
    std::set<int> seen;
    for (std::size_t i = 0; i < chords.size(); i += 1) {
        seen.insert(chords[i].pc);
    }
    Metrics metrics;
    metrics.distinct = static_cast<int>(seen.size());
    metrics.motion = 0;
    for (std::size_t i = 0; i + 1 < chords.size(); i += 1) {
        int pos_a = (chords[i].pc * 7) % 12;
        int pos_b = (chords[i + 1].pc * 7) % 12;
        int step = pos_b - pos_a;
        if (step < 0) {
            step = -step;
        }
        if (step > 6) {
            step = 12 - step;
        }
        metrics.motion += step;
    }
    metrics.tension = 0;
    for (std::size_t i = 0; i < chords.size(); i += 1) {
        metrics.tension += chordTension(chords[i].pc, chords[i].qual, track.root, track.mode);
    }
    metrics.cadence = 0;
    for (std::size_t i = 0; i + 1 < chords.size(); i += 1) {
        int delta = (chords[i + 1].pc - chords[i].pc + 12) % 12;
        if (delta == 5 && chords[i + 1].pc == track.root) {
            metrics.cadence += 1;
        }
    }
    metrics.complexity = static_cast<int>(chords.size()) * 3 + metrics.distinct * 2 +
        metrics.motion + metrics.tension * 2 + metrics.cadence * 5;
    return metrics;
}

std::vector<std::string> analyzeTrack(const Track &track) {
    Metrics metrics = computeMetrics(track);
    std::vector<std::string> lines;
    lines.push_back(
        "TRACK " + track.tid + " " + noteName(track.root) + " " + track.mode + " " +
        std::to_string(track.tempo) + " " + std::to_string(track.length())
    );
    lines.push_back(
        "METRICS " + std::to_string(metrics.distinct) + " " + std::to_string(metrics.motion) + " " +
        std::to_string(metrics.tension) + " " + std::to_string(metrics.cadence) + " " +
        std::to_string(metrics.complexity)
    );
    std::vector<std::string> rows = chordRows(track);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i]);
    }
    Pattern pattern = intervalPattern(track.chords);
    lines.push_back(
        "PATTERN " + std::to_string(pattern.count) + " " + std::to_string(pattern.first) + "-" +
        std::to_string(pattern.second)
    );
    lines.push_back("END");
    return lines;
}

std::vector<std::string> analyzeAll(Store &store) {
    std::vector<Track> tracks = store.allTracks();
    int qual_counts[7] = {0, 0, 0, 0, 0, 0, 0};
    int root_counts[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::set<int> root_set;
    std::vector<int> scores;
    int total_chords = 0;
    int total_tension = 0;
    int total_complexity = 0;
    for (std::size_t t = 0; t < tracks.size(); t += 1) {
        const Track &track = tracks[t];
        for (std::size_t i = 0; i < track.chords.size(); i += 1) {
            const Chord &chord = track.chords[i];
            qual_counts[chord.qual] += 1;
            root_counts[chord.pc] += 1;
            root_set.insert(chord.pc);
            total_chords += 1;
            total_tension += chordTension(chord.pc, chord.qual, track.root, track.mode);
        }
        Metrics metrics = computeMetrics(track);
        total_complexity += metrics.complexity;
        scores.push_back(metrics.complexity);
    }
    int mean = 0;
    int median = 0;
    if (!tracks.empty()) {
        mean = total_complexity / static_cast<int>(tracks.size());
        std::sort(scores.begin(), scores.end());
        median = scores[(scores.size() - 1) / 2];
    }
    std::string qual_line = "QUAL";
    for (int i = 0; i < 7; i += 1) {
        qual_line += " " + std::to_string(qual_counts[i]);
    }
    std::string root_line = "ROOT";
    for (int i = 0; i < 12; i += 1) {
        root_line += " " + std::to_string(root_counts[i]);
    }
    std::vector<std::string> lines;
    lines.push_back(
        "STATS " + std::to_string(tracks.size()) + " " + std::to_string(total_chords) + " " +
        std::to_string(mean) + " " + std::to_string(median) + " " +
        std::to_string(root_set.size()) + " " + std::to_string(total_tension)
    );
    lines.push_back(qual_line);
    lines.push_back(root_line);
    lines.push_back("END");
    return lines;
}
