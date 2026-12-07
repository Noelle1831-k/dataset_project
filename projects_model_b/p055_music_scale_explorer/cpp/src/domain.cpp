#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<int> Scale::pitchClasses() const {
    vector<int> pitches;
    int cursor = root;
    for (int step : steps) {
        pitches.push_back(cursor % 12);
        cursor += step;
    }
    return pitches;
}

int Scale::uniqueCount() const {
    set<int> seen;
    for (int pitch : pitchClasses()) {
        seen.insert(pitch);
    }
    return static_cast<int>(seen.size());
}

int Scale::span() const {
    int total = 0;
    for (int step : steps) {
        total += step;
    }
    return total;
}

int Scale::degrees() const {
    return static_cast<int>(steps.size());
}

string Scale::patternText() const {
    ostringstream out;
    for (size_t index = 0; index < steps.size(); ++index) {
        if (index != 0) {
            out << ',';
        }
        out << steps[index];
    }
    return out.str();
}

string Scale::pitchesText() const {
    ostringstream out;
    vector<int> pitches = pitchClasses();
    for (size_t index = 0; index < pitches.size(); ++index) {
        if (index != 0) {
            out << ',';
        }
        out << pitches[index];
    }
    return out.str();
}

ScaleState Scale::toState() const {
    ScaleState state;
    state.id = id;
    state.name = name;
    state.root = root;
    state.rating = rating;
    state.steps = steps;
    return state;
}

Scale Scale::fromState(const ScaleState &state) {
    Scale scale;
    scale.id = state.id;
    scale.name = state.name;
    scale.root = state.root;
    scale.rating = state.rating;
    scale.steps = state.steps;
    return scale;
}

Scale buildScale(const string &id, const string &name, int root, int rating,
                 const vector<int> &steps) {
    Scale scale;
    scale.id = id;
    scale.name = name;
    scale.root = root;
    scale.rating = rating;
    scale.steps = steps;
    return scale;
}

Scale changedScale(const Scale &scale, const ScalePatch &patch) {
    Scale next = scale;
    if (patch.hasName) {
        next.name = patch.name;
    }
    if (patch.hasRoot) {
        next.root = patch.root;
    }
    if (patch.hasPattern) {
        next.steps = patch.steps;
    }
    if (patch.hasRating) {
        next.rating = patch.rating;
    }
    return next;
}

} // namespace engine
