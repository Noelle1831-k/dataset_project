#include "common.h"

int64_t dom_score(int64_t quality, int64_t motion, int64_t tilt) {
    const int64_t mg = motion > 45 ? motion - 45 : 45 - motion;
    const int64_t tg = tilt > 50 ? tilt - 50 : 50 - tilt;
    return quality * 60 + (100 - mg) * 25 + (100 - tg) * 15;
}

const char *dom_action(int64_t duration, int64_t quality, int64_t motion,
                       int64_t tilt, int64_t score) {
    if (duration > 180000) return "TRIM";
    if (quality < 45) return "COLOR_BOOST";
    if (motion >= 78) return "STABILIZE";
    if (tilt >= 68) return "REFRAME";
    if (score >= 7200) return "KEEP";
    return "BALANCE";
}

StatusCode dom_make_clip(const char *cid, int64_t duration, int64_t quality,
                         int64_t motion, int64_t tilt, Clip *out) {
    if (duration < 1000 || duration > 600000) return ST_RANGE;
    if (quality < 0 || quality > 100 || motion < 0 || motion > 100) return ST_RANGE;
    if (tilt < 0 || tilt > 100) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", cid);
    out->dur = duration;
    out->quality = quality;
    out->motion = motion;
    out->tilt = tilt;
    out->score = dom_score(quality, motion, tilt);
    snprintf(out->action, sizeof(out->action), "%s",
             dom_action(duration, quality, motion, tilt, out->score));
    return ST_OK;
}

StatusCode dom_update_clip(const Clip *src, bool has_quality, int64_t quality,
                           bool has_motion, int64_t motion, bool has_tilt,
                           int64_t tilt, Clip *out) {
    const int64_t q = has_quality ? quality : src->quality;
    const int64_t m = has_motion ? motion : src->motion;
    const int64_t t = has_tilt ? tilt : src->tilt;
    if (q < 0 || q > 100 || m < 0 || m > 100 || t < 0 || t > 100) return ST_RANGE;
    *out = *src;
    out->quality = q;
    out->motion = m;
    out->tilt = t;
    out->score = dom_score(q, m, t);
    snprintf(out->action, sizeof(out->action), "%s",
             dom_action(src->dur, q, m, t, out->score));
    return ST_OK;
}
