#include "common.h"

static void set_id(Track *track, const char *id) {
    snprintf(track->id, sizeof(track->id), "%s", id);
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int64_t dom_energy(const Track *track) {
    return (track->bpm * track->gain * track->beats) / 1000;
}

Track dom_make_track(const char *id, int64_t bpm, int64_t gain, int64_t beats) {
    Track track;
    memset(&track, 0, sizeof(track));
    set_id(&track, id);
    track.bpm = bpm;
    track.gain = gain;
    track.beats = beats;
    return track;
}

Track dom_blend_track(const char *id, const Track *left, const Track *right,
                      int64_t fade, int64_t shift) {
    int64_t left_weight = 1000 - fade;
    int64_t bpm = (left->bpm * left_weight + right->bpm * fade) / 1000;
    int64_t raw_gain = (left->gain * left_weight + right->gain * fade) / 1000;
    int64_t gain = dom_clamp(raw_gain + shift * 25, 0, 2000);
    int64_t beats = (left->beats + right->beats) / 2;
    return dom_make_track(id, dom_clamp(bpm, 40, 300), gain,
                          dom_clamp(beats, 1, 512));
}
