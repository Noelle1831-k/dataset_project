#include "app.hpp"

bool better(const Track &left, const Track &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<Track> insertionSort(const std::vector<Track> &tracks) {
    std::vector<Track> ordered = tracks;
    int index = 1;
    while (index < (int)ordered.size()) {
        Track current = ordered[index];
        int cursor = index - 1;
        while (cursor >= 0 && better(current, ordered[cursor])) {
            ordered[cursor + 1] = ordered[cursor];
            cursor -= 1;
        }
        ordered[cursor + 1] = current;
        index += 1;
    }
    return ordered;
}

std::vector<std::string> rankTracks(const std::vector<Track> &tracks, int k, int &actual) {
    std::vector<Track> ordered = insertionSort(tracks);
    int limit = k;
    if (limit > (int)ordered.size()) {
        limit = (int)ordered.size();
    }
    std::vector<std::string> rows;
    rows.push_back("OK RANK " + std::to_string(limit));
    int position = 1;
    while (position <= limit) {
        const Track &track = ordered[position - 1];
        rows.push_back(std::to_string(position) + " " + track.id + " " + std::to_string(track.score));
        position += 1;
    }
    actual = limit;
    return rows;
}
