#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> EASINGS = {"linear", "ease_in", "ease_out", "ease_in_out"};

const Keyframe *Track::find(i64 frame) const {
    for (const Keyframe &key : keys) {
        if (key.frame == frame) {
            return &key;
        }
    }
    return nullptr;
}

void Track::sort_keys() {
    sort(keys.begin(), keys.end(), [](const Keyframe &left, const Keyframe &right) {
        return left.frame < right.frame;
    });
}

Track engine::build_track(const Args &args) {
    require_keys(args, {"track", "fps", "duration"}, {"track", "fps", "duration"});
    Track track;
    track.name = decode_name(args.at("track"));
    track.fps = decode_int(args.at("fps"), 1, 120);
    track.duration = decode_int(args.at("duration"), 1, MAX_DURATION);
    return track;
}

Keyframe engine::build_keyframe(const Args &args, const Track &track) {
    require_keys(args, {"track", "frame", "value", "easing"},
                 {"track", "frame", "value", "easing"});
    if (track.keys.size() >= static_cast<size_t>(MAX_KEYS)) {
        throw LexError("LIMIT");
    }
    i64 frame = decode_int(args.at("frame"), 0, track.duration);
    if (track.find(frame) != nullptr) {
        throw LexError("DUPLICATE");
    }
    Keyframe key;
    key.frame = frame;
    key.value = decode_int(args.at("value"), 0, MAX_VALUE);
    key.easing = decode_enum(args.at("easing"), EASINGS);
    return key;
}
