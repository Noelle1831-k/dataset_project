#include "common.hpp"
using namespace std;

namespace engine {

static const char* NOTE_NAMES[12] = {"C", "C#", "D", "D#", "E", "F",
                                     "F#", "G", "G#", "A", "A#", "B"};

string dom_note_label(int pitch) {
    int index = pitch % 12;
    if (index < 0) {
        index += 12;
    }
    return NOTE_NAMES[index];
}

Status dom_make_scale(const string& sid, const string& name, int root,
                      int octaves, Scale& out) {
    if (sid.empty() || sid.size() > 16 || name.empty() || name.size() > 24) {
        return Status::BadValue;
    }
    if (root < 0 || root > 127 || octaves < 1 || octaves > 8) {
        return Status::BadValue;
    }
    out = Scale(sid, name, root, octaves);
    return Status::Ok;
}

int dom_scale_span(const Scale& scale) {
    if (scale.pitches.empty()) {
        return 0;
    }
    int low = scale.pitches.begin()->first;
    int high = scale.pitches.rbegin()->first;
    return high - low;
}

bool dom_can_add(const Scale& scale, int pitch) {
    return scale.pitches.count(pitch) == 0 && scale.pitches.size() < 64;
}

PitchSnapshot dom_snapshot(const Scale& scale) {
    PitchSnapshot snapshot;
    snapshot.reserve(scale.pitches.size());
    for (const auto& entry : scale.pitches) {
        snapshot.push_back(entry);
    }
    return snapshot;
}

void dom_restore(Scale& scale, const PitchSnapshot& snapshot) {
    scale.pitches.clear();
    for (const auto& entry : snapshot) {
        scale.pitches[entry.first] = entry.second;
    }
    ++scale.version;
}
}  // namespace engine
