#include "common.hpp"
using namespace std;
using namespace engine;

string engine::defaultTrack(const string &kind) {
    return kind == "audio" ? "a1" : "v1";
}

bool engine::trackForKind(const string &kind, const string &track) {
    if (find(TRACKS.begin(), TRACKS.end(), track) == TRACKS.end()) {
        return false;
    }
    if (kind == "audio") {
        return track == "a1" || track == "a2";
    }
    return track == "v1" || track == "v2";
}

void engine::checkAsset(const string &kind, i64 duration) {
    if (find(KINDS.begin(), KINDS.end(), kind) == KINDS.end()) {
        throw ProtocolError("SYNTAX");
    }
    if (duration < 1 || duration > MAX_TIME) {
        throw ProtocolError("RANGE");
    }
}

void engine::checkTrim(const Asset &asset, i64 in, i64 out, i64 start) {
    if (start < 0 || start > MAX_TIME) {
        throw ProtocolError("RANGE");
    }
    if (in < 0 || out <= in || out > asset.duration) {
        throw ProtocolError("RANGE");
    }
}

void engine::checkEffect(const string &effect, int strength) {
    if (find(EFFECTS.begin(), EFFECTS.end(), effect) == EFFECTS.end()) {
        throw ProtocolError("SYNTAX");
    }
    if (strength < 0 || strength > 100) {
        throw ProtocolError("RANGE");
    }
    if (effect == "none" && strength != 0) {
        throw ProtocolError("STATE");
    }
    if (effect != "none" && strength == 0) {
        throw ProtocolError("RANGE");
    }
}

void engine::checkGain(i64 gain) {
    if (gain < -1000 || gain > 1000) {
        throw ProtocolError("RANGE");
    }
}

Asset engine::makeAsset(const string &ident, const string &kind, i64 duration) {
    checkAsset(kind, duration);
    return Asset{ident, kind, duration};
}

Clip engine::makeClip(const string &ident, const Asset &asset,
                      const string &track, i64 start, i64 in, i64 out,
                      const string &effect, int strength, i64 gain) {
    checkTrim(asset, in, out, start);
    if (!trackForKind(asset.kind, track)) {
        throw ProtocolError("STATE");
    }
    checkEffect(effect, strength);
    checkGain(gain);
    return Clip{ident, asset.ident, track, effect, start, in, out, strength, gain};
}
