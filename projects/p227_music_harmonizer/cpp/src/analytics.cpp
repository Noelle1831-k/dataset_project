#include "app.hpp"

#include <algorithm>

namespace app {

int mean_value(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return total / static_cast<int>(values.size());
}

int median_value(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Aggregate aggregate(const Store &store) {
    std::vector<int> tempos;
    std::vector<int> scores;
    std::vector<int> levels;
    int note_total = 0;
    int harmony_total = 0;
    for (std::size_t index = 0; index < store.tracks.size(); ++index) {
        const Track &track = store.tracks[index];
        tempos.push_back(track.tempo);
        scores.push_back(track.score);
        levels.push_back(track.level);
        note_total += track.note_count();
        harmony_total += track.harmony_count();
    }
    Aggregate data;
    data.tracks = store.count();
    data.notes = note_total;
    data.harmony = harmony_total;
    data.avg_tempo = mean_value(tempos);
    data.median_tempo = median_value(tempos);
    data.avg_level = mean_value(levels);
    data.max_score = 0;
    data.min_score = 0;
    if (!scores.empty()) {
        data.max_score = scores[0];
        data.min_score = scores[0];
        for (std::size_t index = 1; index < scores.size(); ++index) {
            if (scores[index] > data.max_score) {
                data.max_score = scores[index];
            }
            if (scores[index] < data.min_score) {
                data.min_score = scores[index];
            }
        }
    }
    return data;
}

std::string stats_line(const Store &store) {
    Aggregate data = aggregate(store);
    return "STATS tracks=" + std::to_string(data.tracks) +
           " notes=" + std::to_string(data.notes) +
           " harmony=" + std::to_string(data.harmony) +
           " avg_tempo=" + std::to_string(data.avg_tempo) +
           " median_tempo=" + std::to_string(data.median_tempo) +
           " avg_level=" + std::to_string(data.avg_level) +
           " max_score=" + std::to_string(data.max_score) +
           " min_score=" + std::to_string(data.min_score);
}

}  // namespace app
