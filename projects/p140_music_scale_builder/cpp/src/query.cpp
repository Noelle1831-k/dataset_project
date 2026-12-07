#include "app.hpp"

using namespace std;

string show_scale(State &state, Request &req) {
    if (!req.arity(2)) {
        return failure(req);
    }
    string id = req.ident(1);
    if (!req.error.empty()) {
        return failure(req);
    }
    Scale *scale = find_scale(state, id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    string out = "SCALE " + scale->id + " " + to_string(scale->root) + " " + to_string(scale->lo) + " " + to_string(scale->hi) + " " + to_string(scale->degrees.size()) + "\n";
    int prev = 0;
    for (size_t index = 0; index < scale->degrees.size(); index += 1) {
        int semitone = scale->degrees[index];
        out += "DEG " + to_string(index + 1) + " " + to_string(semitone) + " " + to_string(semitone - prev) + "\n";
        prev = semitone;
    }
    int position = 0;
    for (int octave = scale->lo; octave <= scale->hi; octave += 1) {
        for (size_t index = 0; index < scale->degrees.size(); index += 1) {
            position += 1;
            int midi = 12 * (octave + 1) + scale->root + scale->degrees[index];
            out += "PITCH " + to_string(position) + " " + to_string(midi) + "\n";
        }
    }
    int span = scale_span(*scale);
    out += "SPAN " + to_string(span) + "\n";
    out += "CENTS " + to_string(span * 100);
    return out;
}

string list_scales(State &state, Request &req) {
    if (!req.arity(2)) {
        return failure(req);
    }
    string token = req.tokens[1];
    int filter_root = -1;
    bool filtered = false;
    if (token != "*") {
        filtered = true;
        req.ranged(1, 0, 11, filter_root);
        if (!req.error.empty()) {
            return failure(req);
        }
    }
    vector<Scale> rows = state.scales;
    sort(rows.begin(), rows.end(), [](const Scale &left, const Scale &right) {
        return left.id < right.id;
    });
    string out;
    int matched = 0;
    for (size_t index = 0; index < rows.size(); index += 1) {
        const Scale &scale = rows[index];
        if (filtered && scale.root != filter_root) {
            continue;
        }
        matched += 1;
        out += "SCALE " + scale.id + " " + to_string(scale.root) + " " + to_string(scale.lo) + " " + to_string(scale.hi) + " " + to_string(scale.degrees.size()) + "\n";
    }
    out += "COUNT " + to_string(matched);
    return out;
}
