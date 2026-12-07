#include "common.h"

static const char *const EASINGS[] = {"linear", "ease_in", "ease_out", "ease_in_out"};

const Keyframe *dom_find_key(const Track *track, int64_t frame)
{
    for (int i = 0; i < track->key_count; ++i) {
        if (track->keys[i].frame == frame) {
            return &track->keys[i];
        }
    }
    return NULL;
}

void dom_sort_keys(Track *track)
{
    for (int i = 1; i < track->key_count; ++i) {
        Keyframe key = track->keys[i];
        int j = i - 1;
        while (j >= 0 && track->keys[j].frame > key.frame) {
            track->keys[j + 1] = track->keys[j];
            --j;
        }
        track->keys[j + 1] = key;
    }
}

const char *dom_easing_name(EasingCode code)
{
    if (code >= EASE_LINEAR && code <= EASE_IN_OUT) {
        return EASINGS[(int)code];
    }
    return "linear";
}

StatusCode dom_build_track(const Args *args, Track *track)
{
    static const char *const allowed[] = {"track", "fps", "duration"};
    static const char *const required[] = {"track", "fps", "duration"};
    StatusCode status = lex_validate_args(args, allowed, 3, required, 3);
    if (status != ST_OK) {
        return status;
    }
    memset(track, 0, sizeof(*track));
    status = lex_decode_name(lex_arg_get(args, "track"), track->name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_arg_get(args, "fps"), 1, 120, &track->fps);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_arg_get(args, "duration"), 1, 10000,
                            &track->duration);
    if (status != ST_OK) {
        return status;
    }
    track->key_count = 0;
    return ST_OK;
}

StatusCode dom_build_keyframe(const Args *args, const Track *track,
                              Keyframe *key)
{
    static const char *const allowed[] = {"track", "frame", "value", "easing"};
    static const char *const required[] = {"track", "frame", "value", "easing"};
    StatusCode status = lex_validate_args(args, allowed, 4, required, 4);
    if (status != ST_OK) {
        return status;
    }
    if (track->key_count >= MAX_KEYS) {
        return ST_LIMIT;
    }
    status = lex_decode_int(lex_arg_get(args, "frame"), 0, track->duration,
                            &key->frame);
    if (status != ST_OK) {
        return status;
    }
    if (dom_find_key(track, key->frame) != NULL) {
        return ST_DUPLICATE;
    }
    status = lex_decode_int(lex_arg_get(args, "value"), 0, 10000, &key->value);
    if (status != ST_OK) {
        return status;
    }
    int easing = 0;
    status = lex_decode_enum(lex_arg_get(args, "easing"), EASINGS, 4, &easing);
    if (status != ST_OK) {
        return status;
    }
    key->easing = (EasingCode)easing;
    return ST_OK;
}
