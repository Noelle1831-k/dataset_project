#include "app.hpp"

using namespace std;

vector<int> expand_notes(const Scale &scale, int octaves) {
    int base = 60 + scale.root;
    vector<int> notes;
    int octave = 0;
    while (octave < octaves) {
        int shift = 12 * octave;
        for (size_t index = 0; index < scale.pattern.size(); index += 1) {
            int midi = base + shift + scale.pattern[index];
            if (midi > 127) {
                continue;
            }
            if (midi < 0) {
                continue;
            }
            notes.push_back(midi);
        }
        octave += 1;
    }
    return notes;
}

vector<Scale> filter_by_root(const vector<Scale> &scales, int root_filter) {
    if (root_filter < 0) {
        return scales;
    }
    vector<Scale> kept;
    for (size_t index = 0; index < scales.size(); index += 1) {
        if (scales[index].root == root_filter) {
            kept.push_back(scales[index]);
        }
    }
    return kept;
}

string cmd_notes(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    const string &scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        return "ERR ID";
    }
    Scale *scale = store.find(scale_id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    long long octaves = 0;
    if (!parse_int(tokens[2], octaves)) {
        return "ERR ARG";
    }
    if (octaves < kMinOctaves || octaves > kMaxOctaves) {
        return "ERR ARG";
    }
    vector<int> notes = expand_notes(*scale, static_cast<int>(octaves));
    string line = "NOTES " + scale_id + " " + to_string(static_cast<int>(notes.size()));
    for (size_t index = 0; index < notes.size(); index += 1) {
        line += " " + to_string(notes[index]) + ":" + note_name(notes[index]);
    }
    return line;
}
