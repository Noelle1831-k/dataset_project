#include "app.h"

static void set_output(char *out, size_t out_size, const char *text) {
    snprintf(out, out_size, "%s", text);
}

static long long duration_of(const Clip *clip) {
    return clip->end - clip->start;
}

int add_clip(Store *store, const char *clip_id, const char *source,
    const char *start_text, const char *end_text, char *out, size_t out_size) {
    if (!valid_token(clip_id, 32) || !valid_token(source, 64)) {
        set_output(out, out_size, "ERR ARG");
        return 0;
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(start_text, &start) || !parse_int(end_text, &end)) {
        set_output(out, out_size, "ERR ARG");
        return 0;
    }
    if (!in_range(start, 0, MAX_MS) || !in_range(end, 0, MAX_MS) || end <= start) {
        set_output(out, out_size, "ERR RANGE");
        return 0;
    }
    if (has_clip(store, clip_id)) {
        set_output(out, out_size, "ERR DUP");
        return 0;
    }
    Clip clip;
    snprintf(clip.id, ID_MAX, "%s", clip_id);
    snprintf(clip.source, SOURCE_MAX, "%s", source);
    clip.start = start;
    clip.end = end;
    put_clip(store, &clip);
    record_add(store, clip_id);
    snprintf(out, out_size, "OK %s %lld", clip_id, duration_of(&clip));
    return 1;
}

int trim_clip(Store *store, const char *clip_id, const char *start_text,
    const char *end_text, char *out, size_t out_size) {
    if (!valid_token(clip_id, 32)) {
        set_output(out, out_size, "ERR ARG");
        return 0;
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(start_text, &start) || !parse_int(end_text, &end)) {
        set_output(out, out_size, "ERR ARG");
        return 0;
    }
    if (!in_range(start, 0, MAX_MS) || !in_range(end, 0, MAX_MS) || end <= start) {
        set_output(out, out_size, "ERR RANGE");
        return 0;
    }
    Clip *old = find_clip(store, clip_id);
    if (old == NULL) {
        set_output(out, out_size, "ERR NOTFOUND");
        return 0;
    }
    if (start < old->start || end > old->end) {
        set_output(out, out_size, "ERR RANGE");
        return 0;
    }
    record_change(store, ACT_TRIM, old);
    old->start = start;
    old->end = end;
    snprintf(out, out_size, "OK %s %lld", clip_id, duration_of(old));
    return 1;
}

int delete_clip(Store *store, const char *clip_id, char *out, size_t out_size) {
    if (!valid_token(clip_id, 32)) {
        set_output(out, out_size, "ERR ARG");
        return 0;
    }
    Clip *old = find_clip(store, clip_id);
    if (old == NULL) {
        set_output(out, out_size, "ERR NOTFOUND");
        return 0;
    }
    record_change(store, ACT_DELETE, old);
    remove_clip(store, clip_id);
    snprintf(out, out_size, "OK %s", clip_id);
    return 1;
}
