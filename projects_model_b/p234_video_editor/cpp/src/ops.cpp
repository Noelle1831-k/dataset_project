#include "common.hpp"
using namespace std;
using namespace engine;

void OperationEngine::gate() {
    if (!journal_.canRecord()) {
        throw ProtocolError("FULL");
    }
}

vector<string> OperationEngine::handleImport(const vector<string> &tokens) {
    Values values = parseKv(tokens, {"id", "kind", "dur"}, {"id", "kind", "dur"});
    string ident = requireId(values.at("id"));
    i64 duration = intField(values, "dur");
    Asset asset = makeAsset(ident, values.at("kind"), duration);
    gate();
    registry_.addAsset(asset);
    journal_.record(registry_);
    return {"OK IMPORT id=" + ident + " assets=" + to_string(registry_.assetCount())};
}

vector<string> OperationEngine::handlePlace(const vector<string> &tokens) {
    Values values = parseKv(tokens, {"asset", "at", "in", "out", "track"},
                            {"asset", "at", "in", "out"});
    const Asset &asset = registry_.getAsset(requireId(values.at("asset")));
    string track = values.count("track") ? values.at("track") : defaultTrack(asset.kind);
    if (!trackForKind(asset.kind, track)) {
        throw ProtocolError("STATE");
    }
    i64 start = intField(values, "at");
    i64 in = intField(values, "in");
    i64 out = intField(values, "out");
    gate();
    Clip clip = registry_.addClip(asset, track, start, in, out, "none", 0, 0);
    journal_.record(registry_);
    return {"OK PLACE id=" + clip.ident + " dur=" + to_string(clip.duration()) +
            " clips=" + to_string(registry_.clipCount())};
}

vector<string> OperationEngine::handleModify(const vector<string> &tokens) {
    Values values = parseKv(tokens,
        {"id", "at", "in", "out", "track", "effect", "strength", "gain"}, {"id"});
    bool hasField = false;
    for (const string &key : {"at", "in", "out", "track", "effect", "strength", "gain"}) {
        hasField = hasField || values.count(key) != 0;
    }
    if (!hasField) {
        throw ProtocolError("SYNTAX");
    }
    const Clip &old = registry_.getClip(requireId(values.at("id")));
    const Asset &asset = registry_.getAsset(old.asset);
    i64 start = intField(values, "at", old.start);
    i64 in = intField(values, "in", old.in);
    i64 out = intField(values, "out", old.out);
    string track = values.count("track") ? values.at("track") : old.track;
    if (!trackForKind(asset.kind, track)) {
        throw ProtocolError("STATE");
    }
    string effect = old.effect;
    int strength = old.strength;
    if (values.count("effect") != 0) {
        effect = values.at("effect");
        if (values.count("strength") != 0) {
            strength = static_cast<int>(intField(values, "strength", nullopt, 0, 100));
        } else {
            strength = effect == "none" ? 0 : 50;
        }
    } else if (values.count("strength") != 0) {
        strength = static_cast<int>(intField(values, "strength", nullopt, 0, 100));
    }
    i64 gain = intField(values, "gain", old.gain, -1000, 1000);
    checkEffect(effect, strength);
    checkTrim(asset, in, out, start);
    gate();
    Clip candidate = old;
    candidate.track = track;
    candidate.start = start;
    candidate.in = in;
    candidate.out = out;
    candidate.effect = effect;
    candidate.strength = strength;
    candidate.gain = gain;
    registry_.replaceClip(candidate);
    journal_.record(registry_);
    return {"OK MODIFY id=" + candidate.ident + " start=" + to_string(start) +
            " dur=" + to_string(candidate.duration()) + " track=" + track +
            " effect=" + effect + " strength=" + to_string(strength) +
            " gain=" + to_string(gain)};
}

vector<string> OperationEngine::handleRemove(const vector<string> &tokens) {
    Values values = parseKv(tokens, {"id"}, {"id"});
    string ident = requireId(values.at("id"));
    registry_.getClip(ident);
    gate();
    registry_.removeClip(ident);
    journal_.record(registry_);
    return {"OK REMOVE id=" + ident + " clips=" + to_string(registry_.clipCount())};
}

vector<string> OperationEngine::handleRollback(const vector<string> &tokens) {
    Values values = parseKv(tokens, {"version"}, {"version"});
    i64 target = intField(values, "version");
    registry_ = journal_.restore(target);
    return {"OK ROLLBACK version=" + to_string(target) + " assets=" +
            to_string(registry_.assetCount()) + " clips=" +
            to_string(registry_.clipCount())};
}

vector<string> OperationEngine::handleFilter(const vector<string> &tokens) {
    return runFilter(registry_, tokens);
}

vector<string> OperationEngine::handleReport(const vector<string> &tokens) {
    return runReport(registry_, tokens);
}
