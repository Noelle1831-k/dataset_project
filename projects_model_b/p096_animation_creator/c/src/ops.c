#include "common.h"

static StatusCode op_register(Ops *ops, const Args *args, Lines *out)
{
    Track track;
    StatusCode status = dom_build_track(args, &track);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(ops->registry, track.name) != NULL) {
        return ST_DUPLICATE;
    }
    if (ops->registry->count >= MAX_TRACKS) {
        return ST_LIMIT;
    }
    status = jrn_record(ops->journal, ops->registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(ops->registry, &track);
    if (status != ST_OK) {
        return status;
    }
    if (!lines_push(out, "OK REGISTERED track=%s fps=%" PRId64 " duration=%" PRId64,
                    track.name, track.fps, track.duration)) {
        return ST_INTERNAL;
    }
    return ST_OK;
}

static StatusCode op_keyframe(Ops *ops, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"track", "frame", "value", "easing"};
    static const char *const required[] = {"track", "frame", "value", "easing"};
    StatusCode status = lex_validate_args(args, allowed, 4, required, 4);
    if (status != ST_OK) {
        return status;
    }
    char name[MAX_NAME + 1];
    status = lex_decode_name(lex_arg_get(args, "track"), name);
    if (status != ST_OK) {
        return status;
    }
    Track *track = reg_find(ops->registry, name);
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    Keyframe key;
    status = dom_build_keyframe(args, track, &key);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(ops->journal, ops->registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_key(ops->registry, track, &key);
    if (status != ST_OK) {
        return status;
    }
    if (!lines_push(out,
                    "OK KEYFRAME track=%s frame=%" PRId64 " value=%" PRId64
                    " easing=%s count=%d", track->name, key.frame, key.value,
                    dom_easing_name(key.easing), track->key_count)) {
        return ST_INTERNAL;
    }
    return ST_OK;
}

static StatusCode op_remove(Ops *ops, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"track", "frame"};
    static const char *const required[] = {"track", "frame"};
    StatusCode status = lex_validate_args(args, allowed, 2, required, 2);
    if (status != ST_OK) {
        return status;
    }
    char name[MAX_NAME + 1];
    status = lex_decode_name(lex_arg_get(args, "track"), name);
    if (status != ST_OK) {
        return status;
    }
    Track *track = reg_find(ops->registry, name);
    if (track == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t frame = 0;
    status = lex_decode_int(lex_arg_get(args, "frame"), 0, track->duration, &frame);
    if (status != ST_OK) {
        return status;
    }
    if (dom_find_key(track, frame) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(ops->journal, ops->registry);
    if (status != ST_OK) {
        return status;
    }
    reg_remove_key(ops->registry, track, frame);
    if (!lines_push(out, "OK REMOVED track=%s frame=%" PRId64 " count=%d",
                    track->name, frame, track->key_count)) {
        return ST_INTERNAL;
    }
    return ST_OK;
}

static StatusCode op_rollback(Ops *ops, const Args *args, Lines *out)
{
    static const char *const allowed[] = {"n"};
    static const char *const required[] = {"n"};
    StatusCode status = lex_validate_args(args, allowed, 1, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_decode_int(lex_arg_get(args, "n"), 1, MAX_HISTORY, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(ops->journal, ops->registry, steps);
    if (status != ST_OK) {
        return status;
    }
    if (!lines_push(out, "OK ROLLBACK n=%" PRId64 " tracks=%d", steps,
                    ops->registry->count)) {
        return ST_INTERNAL;
    }
    return ST_OK;
}

StatusCode ops_execute(Ops *ops, const char *command, const Args *args,
                       Lines *out)
{
    if (strcmp(command, "REGISTER") == 0) {
        return op_register(ops, args, out);
    }
    if (strcmp(command, "KEYFRAME") == 0) {
        return op_keyframe(ops, args, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return op_remove(ops, args, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return op_rollback(ops, args, out);
    }
    return ST_UNKNOWN;
}
