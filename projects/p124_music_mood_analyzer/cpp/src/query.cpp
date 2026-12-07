#include "app.hpp"

std::vector<Track> filterByMood(const std::vector<Track> &tracks, const std::string &mood) {
    std::vector<Track> kept;
    for (std::size_t index = 0; index < tracks.size(); index += 1) {
        if (tracks[index].mood == mood) {
            kept.push_back(tracks[index]);
        }
    }
    return kept;
}

bool resolveMood(const std::string &text, std::string &out) {
    std::string candidate = text;
    for (std::size_t index = 0; index < candidate.size(); index += 1) {
        char ch = candidate[index];
        if (ch >= 'A' && ch <= 'Z') {
            candidate[index] = (char)(ch + 32);
        }
    }
    const char *names[7] = {"euphoric", "energetic", "happy", "calm", "melancholic", "mellow", "tense"};
    for (int index = 0; index < 7; index += 1) {
        if (candidate == names[index]) {
            out = names[index];
            return true;
        }
    }
    return false;
}

std::string formatShow(const Track &track) {
    std::string line = "OK SHOW " + track.id;
    std::vector<int> values = track.features();
    for (std::size_t index = 0; index < values.size(); index += 1) {
        line += " " + std::to_string(values[index]);
    }
    line += " " + track.mood + " " + std::to_string(track.score);
    return line;
}

std::vector<std::string> formatList(const Store &store, const std::string &mood, bool useMood) {
    std::vector<Track> tracks = store.all();
    if (useMood) {
        tracks = filterByMood(tracks, mood);
    }
    std::vector<std::string> lines;
    std::vector<std::string> rows;
    for (std::size_t index = 0; index < tracks.size(); index += 1) {
        const Track &track = tracks[index];
        rows.push_back(track.id + " " + track.mood + " " + std::to_string(track.score));
    }
    lines.push_back("OK LIST " + std::to_string((int)rows.size()));
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back(rows[index]);
    }
    return lines;
}

std::string summarizeIds(const std::vector<Track> &tracks) {
    if (tracks.empty()) {
        return "-";
    }
    std::string joined = "";
    std::size_t index = 0;
    while (index < tracks.size() && index < 6) {
        if (index > 0) {
            joined += ",";
        }
        joined += tracks[index].id;
        index += 1;
    }
    if (tracks.size() > 6) {
        joined += ",...";
    }
    return joined;
}
