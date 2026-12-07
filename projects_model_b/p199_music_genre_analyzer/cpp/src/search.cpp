#include "common.hpp"

using namespace std;

namespace engine {

bool matchesFilter(const Track &track, const FilterSpec &spec) {
    if (spec.has_genre && track.genre != spec.genre) {
        return false;
    }
    if (spec.has_min_confidence && track.confidence < spec.min_confidence) {
        return false;
    }
    if (spec.has_max_confidence && track.confidence > spec.max_confidence) {
        return false;
    }
    if (spec.has_min_energy && track.energy < spec.min_energy) {
        return false;
    }
    if (spec.has_max_energy && track.energy > spec.max_energy) {
        return false;
    }
    if (spec.has_max_tempo && track.tempo > spec.max_tempo) {
        return false;
    }
    return true;
}

vector<Track> filterTracks(const vector<Track> &tracks, const FilterSpec &spec) {
    vector<Track> matched;
    for (const auto &track : tracks) {
        if (matchesFilter(track, spec)) {
            matched.push_back(track);
        }
    }
    sort(matched.begin(), matched.end(), [&spec](const Track &left, const Track &right) {
        if (spec.sort_field != "id") {
            i64 left_value = 0;
            i64 right_value = 0;
            if (spec.sort_field == "confidence") {
                left_value = left.confidence;
                right_value = right.confidence;
            } else if (spec.sort_field == "energy") {
                left_value = left.energy;
                right_value = right.energy;
            } else {
                left_value = left.tempo;
                right_value = right.tempo;
            }
            if (left_value != right_value) {
                return spec.direction == "desc" ? left_value > right_value : left_value < right_value;
            }
            return left.id < right.id;
        }
        return spec.direction == "desc" ? left.id > right.id : left.id < right.id;
    });
    if (spec.has_limit && matched.size() > static_cast<size_t>(spec.limit)) {
        matched.resize(static_cast<size_t>(spec.limit));
    }
    return matched;
}

LeaderboardResult rankTracks(const vector<Track> &tracks, const string &metric,
                             const string &genre, bool has_genre, i64 limit) {
    LeaderboardResult result;
    for (const auto &track : tracks) {
        if (!has_genre || track.genre == genre) {
            result.eligible.push_back(track);
        }
    }
    sort(result.eligible.begin(), result.eligible.end(), [&metric](const Track &left, const Track &right) {
        i64 left_value = metric == "energy" ? left.energy : metric == "tempo" ? left.tempo : left.confidence;
        i64 right_value = metric == "energy" ? right.energy : metric == "tempo" ? right.tempo : right.confidence;
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.id < right.id;
    });
    const size_t wanted = static_cast<size_t>(limit);
    const size_t count = min(wanted, result.eligible.size());
    result.top.assign(result.eligible.begin(), result.eligible.begin() + static_cast<long>(count));
    return result;
}

} // namespace engine
