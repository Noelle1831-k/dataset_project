#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {
const char kStyles[][10] = {"pop", "jazz", "classical", "rock", "folk", "edm"};
const char kInstruments[][8] = {"piano", "guitar", "violin", "flute", "synth", "drums"};
}  // namespace

string normalize_style(const string& text) {
    string value;
    for (char ch : text) value.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    for (const char *style : kStyles) {
        if (value == style) return value;
    }
    throw Fault{"ARG"};
}

string normalize_instrument(const string& text) {
    string value;
    for (char ch : text) value.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    for (const char *instrument : kInstruments) {
        if (value == instrument) return value;
    }
    throw Fault{"ARG"};
}

Track build_track(const string& ident, const string& style,
                  const string& instrument, i64 tempo) {
    Track track;
    track.ident = ident;
    track.style = normalize_style(style);
    track.instrument = normalize_instrument(instrument);
    track.tempo = static_cast<int>(tempo);
    return track;
}

Note build_note(const string& name, int dur, int vel) {
    Pitch pitch = decode_pitch(name);
    return Note{pitch.canonical, pitch.midi, dur, vel};
}

i64 track_beats(const Track& track) {
    i64 total = 0;
    for (const Note& note : track.notes) total += note.dur;
    return total;
}

i64 track_velocity(const Track& track) {
    i64 total = 0;
    for (const Note& note : track.notes) total += note.vel;
    return total;
}

pair<int, int> pitch_bounds(const Track& track) {
    if (track.notes.empty()) return {-1, -1};
    int low = track.notes.front().midi;
    int high = low;
    for (size_t index = 1; index < track.notes.size(); ++index) {
        int pitch = track.notes[index].midi;
        if (pitch < low) low = pitch;
        if (pitch > high) high = pitch;
    }
    return {low, high};
}

Track clone_track(const Track& track) {
    Track copy = track;
    copy.notes = track.notes;
    return copy;
}

}  // namespace engine
