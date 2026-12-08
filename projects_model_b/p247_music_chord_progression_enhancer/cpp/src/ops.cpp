#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() {
    journal.reset(registry.snapshot());
}

vector<string> OperationEngine::define(const string &cid, const string &root,
                                      const string &quality, int beats) {
    if (registry.has(cid)) {
        throw CommandError("ERR DUP_ID");
    }
    Chord chord;
    if (registry.add(cid, root, quality, beats, chord) != Status::Ok) {
        throw CommandError("ERR BAD_ID");
    }
    journal.commit(registry.snapshot());
    return {"OK DEFINE " + cid + " " + to_string(dom_score(root, quality, beats, ""))};
}

vector<string> OperationEngine::update(const string &cid, const string &field,
                                      const string &rawValue) {
    const Chord *old = registry.find(cid);
    if (old == nullptr) {
        throw CommandError("ERR NOT_FOUND");
    }
    if (field != "root" && field != "quality" && field != "beats") {
        throw CommandError("ERR BAD_FIELD");
    }
    string root = old->root;
    string quality = old->quality;
    int beats = old->beats;
    if (field == "root") {
        root = lex_root(rawValue);
    } else if (field == "quality") {
        quality = lex_quality(rawValue);
    } else {
        beats = lex_beats(rawValue);
    }
    Chord chord;
    if (registry.update(cid, field, root, quality, beats, chord) != Status::Ok) {
        throw CommandError("ERR NOT_FOUND");
    }
    journal.commit(registry.snapshot());
    string previous = registry.previous_root(cid);
    return {"OK UPDATE " + cid + " " +
            to_string(dom_score(chord.root, chord.quality, chord.beats, previous))};
}

vector<string> OperationEngine::remove(const string &cid) {
    if (registry.remove(cid) != Status::Ok) {
        throw CommandError("ERR NOT_FOUND");
    }
    journal.commit(registry.snapshot());
    return {"OK REMOVE " + cid + " " + to_string(registry.count())};
}

vector<string> OperationEngine::rollback(int steps) {
    int countAfter = 0;
    if (!journal.rollback(registry, steps, countAfter)) {
        throw CommandError("ERR ROLLBACK_RANGE");
    }
    return {"OK ROLLBACK " + to_string(steps) + " " + to_string(countAfter)};
}

vector<string> OperationEngine::suggest(const string &cid) {
    const Chord *chord = registry.find(cid);
    if (chord == nullptr) {
        throw CommandError("ERR NOT_FOUND");
    }
    string extension = EXTENSION.at(chord->quality);
    i64 extScore = TENSION.at(extension) + static_cast<i64>(chord->beats) * 5 + 25;
    int nextIndex = (dom_root_index(chord->root) + 4) % 7;
    string nextRoot = ROOTS[static_cast<size_t>(nextIndex)];
    string subQuality = "sus4";
    if (chord->quality == "maj") {
        subQuality = "min";
    } else if (chord->quality == "min") {
        subQuality = "maj";
    }
    i64 subScore = TENSION.at(subQuality) + static_cast<i64>(chord->beats) * 5 + 40;
    int inversion = (dom_root_index(chord->root) + chord->beats) % 3;
    i64 invScore = 60 + static_cast<i64>(inversion) * 15 + TENSION.at(chord->quality) / 2;
    return {
        "SUGGEST " + cid + " EXT " + extension + " " + to_string(extScore),
        "SUGGEST " + cid + " SUB " + nextRoot + " " + subQuality + " " + to_string(subScore),
        "SUGGEST " + cid + " INV " + to_string(inversion) + " " + to_string(invScore)};
}
