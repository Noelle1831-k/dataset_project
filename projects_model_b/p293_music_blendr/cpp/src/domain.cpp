#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::dom_clamp(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

i64 engine::dom_energy(const Track &track) {
    return (track.bpm * track.gain * track.beats) / 1000;
}

Track engine::dom_make_track(string id, i64 bpm, i64 gain, i64 beats) {
    Track track;
    track.id = std::move(id);
    track.bpm = bpm;
    track.gain = gain;
    track.beats = beats;
    return track;
}

Track engine::dom_blend_track(string id, const Track &left, const Track &right,
                              i64 fade, i64 shift) {
    i64 leftWeight = FADE_MAX - fade;
    i64 bpm = (left.bpm * leftWeight + right.bpm * fade) / FADE_MAX;
    i64 rawGain = (left.gain * leftWeight + right.gain * fade) / FADE_MAX;
    i64 gain = dom_clamp(rawGain + shift * 25, GAIN_MIN, GAIN_MAX);
    i64 beats = (left.beats + right.beats) / 2;
    return dom_make_track(std::move(id), dom_clamp(bpm, BPM_MIN, BPM_MAX),
                          gain, dom_clamp(beats, 1, 512));
}
