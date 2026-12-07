#include "common.hpp"

using namespace std;

namespace engine {

MarkResult Clip::applyMark(i64 frame, i64 bps) {
    MarkResult result;
    map<i64, i64>::iterator it = marks.find(frame);
    if (it != marks.end()) {
        result.hadPrev = true;
        result.prev = it->second;
        motionSum -= it->second;
        it->second = bps;
    } else {
        marks[frame] = bps;
        markCount += 1;
    }
    motionSum += bps;
    return result;
}

MarkResult Clip::clearMark(i64 frame) {
    MarkResult result;
    map<i64, i64>::iterator it = marks.find(frame);
    if (it != marks.end()) {
        result.hadPrev = true;
        result.prev = it->second;
        motionSum -= it->second;
        markCount -= 1;
        marks.erase(it);
    }
    return result;
}

bool Clip::consistent() const {
    i64 counted = 0;
    i64 total = 0;
    for (map<i64, i64>::const_iterator it = marks.begin(); it != marks.end(); ++it) {
        counted += 1;
        total += it->second;
    }
    return counted == markCount && total == motionSum;
}

bool registrationOk(i64 frames, i64 durationMs) {
    return frames >= 1 && frames <= kMaxFrames && durationMs >= 0 && durationMs <= kMaxDurationMs;
}

Clip buildClip(const std::string& id, i64 frames, i64 durationMs) {
    if (!registrationOk(frames, durationMs)) {
        throw ParseError("RANGE", "clip");
    }
    Clip clip;
    clip.id = id;
    clip.frames = frames;
    clip.durationMs = durationMs;
    return clip;
}

std::string labelFor(Status status) {
    if (status == Status::Ok) {
        return "OK";
    }
    if (status == Status::BadArg) {
        return "BAD_ARG";
    }
    if (status == Status::NotFound) {
        return "NOT_FOUND";
    }
    if (status == Status::Empty) {
        return "EMPTY";
    }
    return "UNKNOWN";
}

}  // namespace engine
