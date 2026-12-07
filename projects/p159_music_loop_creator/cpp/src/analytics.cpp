#include "app.hpp"

#include <map>

std::string build_stats(Store &store) {
    const std::vector<Track> &tracks = store.tracks;
    int count = static_cast<int>(tracks.size());
    int beats = total_beats(tracks);
    int active = count_active(tracks);
    std::vector<int> values;
    for (const Track &track : tracks) {
        values.push_back(track.beats);
    }
    int mean = count > 0 ? beats / count : 0;
    int median = median_of(values);
    long long millis = 0;
    if (store.tempo > 0) {
        millis = static_cast<long long>(beats) * 60000LL / store.tempo;
    }
    return "STATS " + std::to_string(count) + " " + std::to_string(beats) +
           " " + std::to_string(mean) + " " + std::to_string(median) +
           " " + std::to_string(active) + " " + std::to_string(store.tempo) +
           " " + std::to_string(millis);
}

std::string histogram(const std::vector<Track> &tracks) {
    std::map<int, int> buckets;
    for (const Track &track : tracks) {
        buckets[track.bars] += 1;
    }
    std::string joined;
    for (const auto &entry : buckets) {
        if (!joined.empty()) {
            joined += " | ";
        }
        joined += std::to_string(entry.first) + ":" + std::to_string(entry.second);
    }
    return joined;
}
