#include "common.hpp"
using namespace std;
using namespace engine;

static const array<string, 12> NOTE_NAMES = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

static const unordered_map<string, vector<int>> SCALE_RECIPES = {
    {"major", {0, 2, 4, 5, 7, 9, 11}},
    {"minor", {0, 2, 3, 5, 7, 8, 10}},
    {"dorian", {0, 2, 3, 5, 7, 9, 10}},
    {"pentatonic", {0, 2, 4, 7, 9}},
    {"blues", {0, 3, 5, 6, 7, 10}},
    {"chromatic", {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}}
};

int engine::parse_root(const string &token) {
    bool digits = !token.empty();
    for (char ch : token) {
        digits = digits && ch >= '0' && ch <= '9';
    }
    if (digits) {
        int value = stoi(token);
        if (value >= 0 && value <= 11) {
            return value;
        }
        throw CommandError("RANGE");
    }
    for (size_t index = 0; index < NOTE_NAMES.size(); ++index) {
        if (NOTE_NAMES[index] == token) {
            return static_cast<int>(index);
        }
    }
    throw CommandError("ARG");
}

string engine::root_name(int pitch) {
    if (pitch < 0 || pitch > 11) {
        throw CommandError("RANGE");
    }
    return NOTE_NAMES[static_cast<size_t>(pitch)];
}

const vector<int> &engine::intervals(const string &scale) {
    auto found = SCALE_RECIPES.find(scale);
    if (found == SCALE_RECIPES.end()) {
        throw CommandError("ARG");
    }
    return found->second;
}

vector<int> engine::notes_for(int root, const string &scale) {
    vector<int> notes;
    for (int step : intervals(scale)) {
        notes.push_back((root + step) % 12);
    }
    return notes;
}

ScaleEntity engine::build_entity(const string &id, int root, const string &scale, int tempo) {
    intervals(scale);
    if (root < 0 || root > 11 || tempo < 40 || tempo > 240) {
        throw CommandError("RANGE");
    }
    ScaleEntity entity{id, root, scale, tempo, 0};
    return entity;
}

ScaleEntity engine::transpose_entity(const ScaleEntity &entity, int semitones) {
    if (semitones < -24 || semitones > 24) {
        throw CommandError("RANGE");
    }
    ScaleEntity shifted = entity;
    shifted.root = (entity.root + semitones) % 12;
    if (shifted.root < 0) {
        shifted.root += 12;
    }
    shifted.shift = entity.shift + semitones;
    return shifted;
}

vector<int> engine::entity_notes(const ScaleEntity &entity) {
    return notes_for(entity.root, entity.scale);
}

int engine::entity_span(const ScaleEntity &entity) {
    const vector<int> &recipe = intervals(entity.scale);
    return recipe.back() - recipe.front();
}

i64 engine::entity_score(const ScaleEntity &entity) {
    return static_cast<i64>(entity_span(entity)) * 100 +
           static_cast<i64>(entity_notes(entity).size()) * 10 + entity.tempo;
}

bool engine::validate_entity(const ScaleEntity &entity) {
    if (entity.id.empty() || entity.root < 0 || entity.root > 11) {
        return false;
    }
    if (SCALE_RECIPES.find(entity.scale) == SCALE_RECIPES.end()) {
        return false;
    }
    if (entity.tempo < 40 || entity.tempo > 240) {
        return false;
    }
    return entity_notes(entity).size() == intervals(entity.scale).size();
}
