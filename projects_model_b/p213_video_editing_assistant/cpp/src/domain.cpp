#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::score_for(i64 quality, i64 motion, i64 tilt) {
    const i64 motion_gap = motion > 45 ? motion - 45 : 45 - motion;
    const i64 tilt_gap = tilt > 50 ? tilt - 50 : 50 - tilt;
    return quality * 60 + (100 - motion_gap) * 25 + (100 - tilt_gap) * 15;
}

string engine::action_for(i64 duration, i64 quality, i64 motion, i64 tilt, i64 score) {
    if (duration > 180000) return "TRIM";
    if (quality < 45) return "COLOR_BOOST";
    if (motion >= 78) return "STABILIZE";
    if (tilt >= 68) return "REFRAME";
    if (score >= 7200) return "KEEP";
    return "BALANCE";
}

Clip engine::make_clip(const string &cid, i64 duration, i64 quality, i64 motion, i64 tilt) {
    if (duration < 1000 || duration > 600000 || quality < 0 || quality > 100) {
        throw ProtocolError{"RANGE"};
    }
    if (motion < 0 || motion > 100 || tilt < 0 || tilt > 100) {
        throw ProtocolError{"RANGE"};
    }
    Clip clip;
    clip.id = cid;
    clip.dur = duration;
    clip.quality = quality;
    clip.motion = motion;
    clip.tilt = tilt;
    clip.score = score_for(quality, motion, tilt);
    clip.action = action_for(duration, quality, motion, tilt, clip.score);
    return clip;
}

Clip engine::update_clip(const Clip &clip, optional<i64> quality,
                         optional<i64> motion, optional<i64> tilt) {
    const i64 q = quality.value_or(clip.quality);
    const i64 m = motion.value_or(clip.motion);
    const i64 t = tilt.value_or(clip.tilt);
    if (q < 0 || q > 100 || m < 0 || m > 100 || t < 0 || t > 100) {
        throw ProtocolError{"RANGE"};
    }
    Clip result = clip;
    result.quality = q;
    result.motion = m;
    result.tilt = t;
    result.score = score_for(q, m, t);
    result.action = action_for(clip.dur, q, m, t, result.score);
    return result;
}
