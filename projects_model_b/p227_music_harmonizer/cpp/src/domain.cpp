#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const map<string, vector<int>> &style_table() {
    static const map<string, vector<int>> table = {
        {"CLASSIC", {3, 7, 12, 16, 19}},
        {"JAZZ", {4, 7, 11, 14, 18}},
        {"FOLK", {2, 5, 9, 12, 16}},
        {"CINEMA", {5, 8, 12, 17, 21}},
    };
    return table;
}

} // namespace

const vector<int> *engine::style_pattern(const string &style) {
    const auto found = style_table().find(style);
    if (found == style_table().end()) {
        return nullptr;
    }
    return &found->second;
}

string engine::normalize_style(const string &token) {
    string style = token;
    for (char &ch : style) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return style_pattern(style) == nullptr ? string() : style;
}

Track engine::build_track(const string &id, i64 key, const string &style,
                          i64 level, const vector<i64> &notes) {
    Track track;
    track.id = id;
    track.key = key;
    track.style = style;
    track.level = level;
    track.notes = notes;
    recompute_harmony(track);
    return track;
}

void engine::recompute_harmony(Track &track) {
    const vector<int> *pattern = style_pattern(track.style);
    const i64 voices = 2 + track.level / 30;
    track.harmony.clear();
    track.total_interval = 0;
    track.tension = 0;
    for (size_t index = 0; index < track.notes.size(); ++index) {
        const i64 base = track.notes[index];
        for (i64 voice = 0; voice < voices; ++voice) {
            const i64 raw = base + (*pattern)[static_cast<size_t>(voice)] +
                            ((track.key + 2 * static_cast<i64>(index) + track.level) % 3) - 1;
            if (raw < 0 || raw > 127) {
                ++track.tension;
            }
            track.harmony.push_back(raw < 0 ? 0 : (raw > 127 ? 127 : raw));
            track.total_interval += raw - base;
        }
    }
    i64 low = 127;
    i64 high = 0;
    for (i64 note : track.harmony) {
        low = min(low, note);
        high = max(high, note);
    }
    track.span = track.harmony.empty() ? 0 : high - low;
    const i64 harmony_count = static_cast<i64>(track.harmony.size());
    track.score = (track.total_interval * 5 + harmony_count * 11 +
                   track.level * 7 + static_cast<i64>(track.notes.size()) * 13) / 10;
}

Track engine::clone_track(const Track &track) {
    Track copy = track;
    return copy;
}
