#include "common.h"

static bool dom_in_list(const char *value, const char *const items[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(value, items[i]) == 0) {
            return true;
        }
    }
    return false;
}

static const char *const KINDS[] = {"video", "audio", "image", "text"};
static const char *const TRACKS[] = {"v1", "v2", "a1", "a2"};
static const char *const EFFECTS[] = {"none", "blur", "sepia", "sharpen"};

int64_t clip_duration(const Clip *clip) {
    return clip->out_ms - clip->in_ms;
}

StatusCode dom_default_track(const char *kind, char *out, size_t cap) {
    const char *track = strcmp(kind, "audio") == 0 ? "a1" : "v1";
    if (strlen(track) + 1 > cap) {
        return ST_RANGE;
    }
    strcpy(out, track);
    return ST_OK;
}

bool dom_track_ok(const char *kind, const char *track) {
    if (!dom_in_list(track, TRACKS, 4)) {
        return false;
    }
    if (strcmp(kind, "audio") == 0) {
        return strcmp(track, "a1") == 0 || strcmp(track, "a2") == 0;
    }
    return strcmp(track, "v1") == 0 || strcmp(track, "v2") == 0;
}

StatusCode dom_check_asset(const char *kind, int64_t duration) {
    if (!dom_in_list(kind, KINDS, 4)) {
        return ST_BAD_ARG;
    }
    if (duration < 1 || duration > MAX_TIME) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_check_trim(const Asset *asset, int64_t in_ms, int64_t out_ms,
                          int64_t start) {
    if (start < 0 || start > MAX_TIME || in_ms < 0 || out_ms <= in_ms ||
        out_ms > asset->duration) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_check_effect(const char *effect, int strength) {
    if (!dom_in_list(effect, EFFECTS, 4)) {
        return ST_BAD_ARG;
    }
    if (strength < 0 || strength > 100) {
        return ST_RANGE;
    }
    if (strcmp(effect, "none") == 0 && strength != 0) {
        return ST_STATE;
    }
    if (strcmp(effect, "none") != 0 && strength == 0) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_check_gain(int64_t gain) {
    return (gain < -1000 || gain > 1000) ? ST_RANGE : ST_OK;
}

StatusCode dom_make_asset(Asset *asset, const char *id, const char *kind,
                          int64_t duration) {
    StatusCode status = dom_check_asset(kind, duration);
    if (status != ST_OK) {
        return status;
    }
    memset(asset, 0, sizeof(*asset));
    snprintf(asset->id, ID_MAX, "%s", id);
    snprintf(asset->kind, KIND_MAX, "%s", kind);
    asset->duration = duration;
    return ST_OK;
}

StatusCode dom_make_clip(Clip *clip, const char *id, const Asset *asset,
                         const char *track, int64_t start, int64_t in_ms,
                         int64_t out_ms, const char *effect, int strength,
                         int64_t gain) {
    StatusCode status = dom_check_trim(asset, in_ms, out_ms, start);
    if (status == ST_OK && !dom_track_ok(asset->kind, track)) {
        status = ST_STATE;
    }
    if (status == ST_OK) {
        status = dom_check_effect(effect, strength);
    }
    if (status == ST_OK) {
        status = dom_check_gain(gain);
    }
    if (status != ST_OK) {
        return status;
    }
    memset(clip, 0, sizeof(*clip));
    snprintf(clip->id, ID_MAX, "%s", id);
    snprintf(clip->asset, ID_MAX, "%s", asset->id);
    snprintf(clip->track, TRACK_MAX, "%s", track);
    snprintf(clip->effect, EFFECT_MAX, "%s", effect);
    clip->start = start;
    clip->in_ms = in_ms;
    clip->out_ms = out_ms;
    clip->strength = strength;
    clip->gain = gain;
    return ST_OK;
}
