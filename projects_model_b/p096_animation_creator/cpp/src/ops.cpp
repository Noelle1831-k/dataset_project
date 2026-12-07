#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_track(const Args &args) {
    Track track = build_track(args);
    if (registry_.find(track.name) != nullptr) {
        throw LexError("DUPLICATE");
    }
    if (registry_.count() >= static_cast<size_t>(MAX_TRACKS)) {
        throw LexError("LIMIT");
    }
    journal_.record(registry_);
    registry_.add(track);
    return {"OK REGISTERED track=" + track.name + " fps=" + to_string(track.fps) +
            " duration=" + to_string(track.duration)};
}

vector<string> OperationEngine::add_keyframe(const Args &args) {
    require_keys(args, {"track", "frame", "value", "easing"},
                 {"track", "frame", "value", "easing"});
    Track *track = registry_.find(decode_name(args.at("track")));
    if (track == nullptr) {
        throw LexError("NOT_FOUND");
    }
    Keyframe key = build_keyframe(args, *track);
    journal_.record(registry_);
    registry_.add_key(track, key);
    return {"OK KEYFRAME track=" + track->name + " frame=" + to_string(key.frame) +
            " value=" + to_string(key.value) + " easing=" + key.easing +
            " count=" + to_string(track->keys.size())};
}

vector<string> OperationEngine::remove_keyframe(const Args &args) {
    require_keys(args, {"track", "frame"}, {"track", "frame"});
    Track *track = registry_.find(decode_name(args.at("track")));
    if (track == nullptr) {
        throw LexError("NOT_FOUND");
    }
    i64 frame = decode_int(args.at("frame"), 0, track->duration);
    if (track->find(frame) == nullptr) {
        throw LexError("NOT_FOUND");
    }
    journal_.record(registry_);
    registry_.remove_key(track, frame);
    return {"OK REMOVED track=" + track->name + " frame=" + to_string(frame) +
            " count=" + to_string(track->keys.size())};
}

vector<string> OperationEngine::undo(const Args &args) {
    require_keys(args, {"n"}, {"n"});
    i64 count = decode_int(args.at("n"), 1, static_cast<i64>(journal_.capacity()));
    if (!journal_.rollback(static_cast<size_t>(count), registry_)) {
        throw LexError("ROLLBACK");
    }
    return {"OK ROLLBACK n=" + to_string(count) + " tracks=" +
            to_string(registry_.count())};
}

vector<string> OperationEngine::execute(const string &command, const Args &args) {
    if (command == "REGISTER") {
        return register_track(args);
    }
    if (command == "KEYFRAME") {
        return add_keyframe(args);
    }
    if (command == "REMOVE") {
        return remove_keyframe(args);
    }
    if (command == "ROLLBACK") {
        return undo(args);
    }
    throw LexError("UNKNOWN");
}
