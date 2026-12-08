#include "common.hpp"

namespace engine {
using namespace std;

bool dom_valid_style(const string& style) {
    return style == "wave" || style == "bars" || style == "heat";
}

vector<i64> dom_initial_values(i64 base_bpm, int bars) {
    vector<i64> values;
    values.reserve(static_cast<size_t>(bars));
    for (int index = 0; index < bars; ++index) {
        values.push_back(base_bpm + ((index * 3) % 7) - 3);
    }
    return values;
}

Track dom_create_track(const string& id, i64 base_bpm, int bars,
                       const string& style) {
    Track track;
    track.id = id;
    track.style = style;
    track.bars = bars;
    track.values = dom_initial_values(base_bpm, bars);
    return track;
}
}
