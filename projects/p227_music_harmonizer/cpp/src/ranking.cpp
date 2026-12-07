#include "app.hpp"

#include <algorithm>

namespace app {

bool precedes(const Track &left, const Track &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.level != right.level) {
        return left.level > right.level;
    }
    return left.id < right.id;
}

bool compare_tracks(const Track &left, const Track &right) {
    return precedes(left, right);
}

std::vector<const Track *> ranked_tracks(Store &store) {
    std::vector<const Track *> ordered;
    for (std::size_t index = 0; index < store.tracks.size(); ++index) {
        ordered.push_back(&store.tracks[index]);
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Track *left, const Track *right) {
                  return compare_tracks(*left, *right);
              });
    return ordered;
}

std::vector<const Track *> top_tracks(Store &store, int limit) {
    std::vector<const Track *> ordered = ranked_tracks(store);
    if (limit < static_cast<int>(ordered.size())) {
        ordered.resize(static_cast<std::size_t>(limit));
    }
    return ordered;
}

std::vector<std::string> ranking_lines(Store &store, int limit) {
    std::vector<const Track *> selected = top_tracks(store, limit);
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(track_line(*selected[index]));
    }
    lines.push_back("TOTAL " + std::to_string(selected.size()));
    return lines;
}

}  // namespace app
