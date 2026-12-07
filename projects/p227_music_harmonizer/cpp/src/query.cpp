#include "app.hpp"

#include <algorithm>

namespace app {

std::string track_line(const Track &track) {
    return "TRACK " + track.id + " " + root_name(track.root) + " " +
           mode_name(track.mode) + " " + std::to_string(track.tempo) + " " +
           std::to_string(track.level) + " " +
           std::to_string(track.note_count()) + " " +
           std::to_string(track.harmony_count()) + " " +
           std::to_string(track.score);
}

std::vector<std::string> all_tracks(Store &store) {
    std::vector<const Track *> ordered;
    for (std::size_t index = 0; index < store.tracks.size(); ++index) {
        ordered.push_back(&store.tracks[index]);
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Track *left, const Track *right) {
                  return left->id < right->id;
              });
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        lines.push_back(track_line(*ordered[index]));
    }
    lines.push_back("TOTAL " + std::to_string(ordered.size()));
    return lines;
}

std::vector<std::string> filter_tracks(Store &store, int minimum) {
    std::vector<const Track *> selected;
    for (std::size_t index = 0; index < store.tracks.size(); ++index) {
        if (store.tracks[index].level >= minimum) {
            selected.push_back(&store.tracks[index]);
        }
    }
    std::sort(selected.begin(), selected.end(),
              [](const Track *left, const Track *right) {
                  return left->id < right->id;
              });
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(track_line(*selected[index]));
    }
    lines.push_back("TOTAL " + std::to_string(selected.size()));
    return lines;
}

bool show_track(Store &store, const std::string &track_id,
                std::vector<std::string> &lines) {
    Track *track = store.find(track_id);
    if (track == nullptr) {
        return false;
    }
    lines.push_back(track_line(*track));
    lines.push_back("NOTES " + track->note_summary());
    lines.push_back("HARMONY " + track->harmony_summary());
    lines.push_back("END");
    return true;
}

}  // namespace app
