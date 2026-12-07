#include "app.hpp"

void sort_tracks(std::vector<Track> &tracks, const std::string &order) {
    if (order == "id") {
        std::sort(tracks.begin(), tracks.end(), [](const Track &a, const Track &b) {
            return a.id < b.id;
        });
    } else if (order == "beats") {
        std::sort(tracks.begin(), tracks.end(), [](const Track &a, const Track &b) {
            if (a.beats != b.beats) {
                return a.beats > b.beats;
            }
            return a.id < b.id;
        });
    } else {
        std::sort(tracks.begin(), tracks.end(), [](const Track &a, const Track &b) {
            if (a.bars != b.bars) {
                return a.bars > b.bars;
            }
            if (a.beats != b.beats) {
                return a.beats > b.beats;
            }
            return a.id < b.id;
        });
    }
}

std::vector<Track> top_by_bars(std::vector<Track> tracks, int limit) {
    if (limit < 0) {
        return std::vector<Track>();
    }
    sort_tracks(tracks, "bars");
    std::size_t wanted = static_cast<std::size_t>(limit);
    if (wanted < tracks.size()) {
        tracks.resize(wanted);
    }
    return tracks;
}

int median_of(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t size = ordered.size();
    std::size_t mid = size / 2;
    if (size % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int bar_span(const std::vector<Track> &tracks) {
    int span = 0;
    for (const Track &track : tracks) {
        span += track.bars;
    }
    return span;
}
