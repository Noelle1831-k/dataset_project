#include "app.hpp"

static const int LIST_LO_MIN = 0;
static const int LIST_HI_MAX = 1000;

std::string parse_range(const std::vector<std::string> &args, int &lo, int &hi) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    if (!parse_int(args[0], lo)) {
        return "ERR RANGE";
    }
    if (!parse_int(args[1], hi)) {
        return "ERR RANGE";
    }
    if (!in_range(lo, LIST_LO_MIN, LIST_HI_MAX)) {
        return "ERR RANGE";
    }
    if (!in_range(hi, LIST_LO_MIN, LIST_HI_MAX)) {
        return "ERR RANGE";
    }
    if (lo > hi) {
        return "ERR RANGE";
    }
    return "";
}

std::vector<Track> scan(const Store &store, int lo, int hi) {
    std::vector<Track> selected;
    std::vector<std::string> ids = store.ids();
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Track *track = store.get(ids[i]);
        if (track == nullptr) {
            continue;
        }
        if (track->bpm < lo || track->bpm > hi) {
            continue;
        }
        selected.push_back(*track);
    }
    return selected;
}

std::vector<std::string> render_list(const std::vector<Track> &tracks) {
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(tracks.size()));
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        const Track &track = tracks[i];
        lines.push_back(track.id + " " + std::to_string(track.bpm) + " " +
                        std::to_string(track.pitch) + " " +
                        std::to_string(track.gain) + " " +
                        std::to_string(track.dur));
    }
    return lines;
}
