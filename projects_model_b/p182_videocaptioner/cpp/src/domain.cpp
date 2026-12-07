#include "common.hpp"

using namespace std;
using namespace engine;

i64 Cue::duration() const {
    return end_ms - start_ms;
}

int Track::cue_count() const {
    return static_cast<int>(cues.size());
}

int Track::average_conf() const {
    if (cues.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const auto &entry : cues) {
        total += entry.second.confidence;
    }
    return static_cast<int>(total / static_cast<i64>(cues.size()));
}

i64 Track::total_duration() const {
    i64 total = 0;
    for (const auto &entry : cues) {
        total += entry.second.duration();
    }
    return total;
}

Track engine::make_track(const string &track_id, const string &lang,
                         i64 duration_ms, int order) {
    Track track;
    track.track_id = track_id;
    track.lang = lang;
    track.duration_ms = duration_ms;
    track.order = order;
    return track;
}

Cue engine::make_cue(i64 start_ms, i64 end_ms, const string &text, int size,
                     const string &color, int confidence) {
    Cue cue;
    cue.start_ms = start_ms;
    cue.end_ms = end_ms;
    cue.text = text;
    cue.size = size;
    cue.color = color;
    cue.confidence = confidence;
    return cue;
}
