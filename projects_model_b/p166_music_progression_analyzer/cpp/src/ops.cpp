#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool sameChords(const vector<Chord> &left, const vector<Chord> &right) {
    if (left.size() != right.size()) {
        return false;
    }
    for (size_t index = 0; index < left.size(); ++index) {
        if (left[index].root != right[index].root || left[index].quality != right[index].quality) {
            return false;
        }
    }
    return true;
}
} // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::define(const Args &args) {
    rejectUnknown(args, set<string>{"id", "key", "mode", "chords"});
    requireArgs(args, {"id", "key", "mode", "chords"});
    vector<Chord> chords = parseChords(args.at("chords"));
    Track track = buildTrack(args.at("id"), args.at("key"), args.at("mode"), chords);
    if (registry_.find(track.ident) != nullptr) {
        throw EngineError("DUPLICATE_ID");
    }
    journal_.record(registry_.snapshot());
    registry_.insert(track);
    registry_.bumpVersion();
    return {"DEFINE ok=1 id=" + track.ident + " version=" + to_string(registry_.version())};
}

vector<string> OperationEngine::update(const Args &args) {
    rejectUnknown(args, set<string>{"id", "key", "mode", "chords"});
    requireArgs(args, {"id"});
    if (!hasArg(args, "key") && !hasArg(args, "mode") && !hasArg(args, "chords")) {
        throw EngineError("BAD_ARG");
    }
    const Track *old = registry_.find(args.at("id"));
    if (old == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    string key = hasArg(args, "key") ? args.at("key") : old->key;
    string mode = hasArg(args, "mode") ? args.at("mode") : old->mode;
    vector<Chord> chords = hasArg(args, "chords") ? parseChords(args.at("chords")) : old->chords;
    bool changed = key != old->key || mode != old->mode || !sameChords(chords, old->chords);
    if (!changed) {
        return {"UPDATE ok=1 id=" + old->ident + " changed=0 version=" +
                to_string(registry_.version())};
    }
    Track fresh = buildTrack(old->ident, key, mode, chords);
    journal_.record(registry_.snapshot());
    registry_.replace(fresh);
    registry_.bumpVersion();
    return {"UPDATE ok=1 id=" + fresh.ident + " changed=1 version=" +
            to_string(registry_.version())};
}

vector<string> OperationEngine::remove(const Args &args) {
    rejectUnknown(args, set<string>{"id"});
    requireArgs(args, {"id"});
    if (registry_.find(args.at("id")) == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    journal_.record(registry_.snapshot());
    registry_.remove(args.at("id"));
    registry_.bumpVersion();
    return {"REMOVE ok=1 id=" + args.at("id") + " version=" + to_string(registry_.version())};
}

vector<string> OperationEngine::rollback(const Args &args) {
    rejectUnknown(args, set<string>{"n"});
    i64 rawSteps = parseInteger(hasArg(args, "n") ? args.at("n") : "1", 1, 1000);
    int steps = static_cast<int>(rawSteps);
    if (!journal_.canRollback(steps)) {
        throw EngineError("NO_HISTORY");
    }
    RegistryState state = journal_.rollback(registry_, steps);
    return {"ROLLBACK ok=1 reverted=" + to_string(steps) + " version=" +
            to_string(state.version) + " tracks=" + to_string(registry_.count())};
}
