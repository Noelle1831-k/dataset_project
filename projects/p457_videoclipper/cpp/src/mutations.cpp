#include "app.hpp"

static long long duration_of(const Clip &clip) {
    return clip.end - clip.start;
}

std::string add_clip(Store &store, const std::string &clip_id,
    const std::string &source, const std::string &start_text,
    const std::string &end_text) {
    if (!valid_token(clip_id, 32) || !valid_token(source, 64)) {
        return "ERR ARG";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(start_text, start) || !parse_int(end_text, end)) {
        return "ERR ARG";
    }
    if (!in_range(start, 0, MAX_MS) || !in_range(end, 0, MAX_MS)) {
        return "ERR RANGE";
    }
    if (end <= start) {
        return "ERR RANGE";
    }
    if (has_clip(store, clip_id)) {
        return "ERR DUP";
    }
    Clip clip;
    clip.id = clip_id;
    clip.source = source;
    clip.start = start;
    clip.end = end;
    put_clip(store, clip);
    record_add(store, clip_id);
    return "OK " + clip_id + " " + std::to_string(duration_of(clip));
}

std::string trim_clip(Store &store, const std::string &clip_id,
    const std::string &start_text, const std::string &end_text) {
    if (!valid_token(clip_id, 32)) {
        return "ERR ARG";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(start_text, start) || !parse_int(end_text, end)) {
        return "ERR ARG";
    }
    if (!in_range(start, 0, MAX_MS) || !in_range(end, 0, MAX_MS)) {
        return "ERR RANGE";
    }
    if (end <= start) {
        return "ERR RANGE";
    }
    Clip *old = find_clip(store, clip_id);
    if (old == nullptr) {
        return "ERR NOTFOUND";
    }
    if (start < old->start || end > old->end) {
        return "ERR RANGE";
    }
    record_change(store, ACT_TRIM, *old);
    old->start = start;
    old->end = end;
    return "OK " + clip_id + " " + std::to_string(duration_of(*old));
}

std::string delete_clip(Store &store, const std::string &clip_id) {
    if (!valid_token(clip_id, 32)) {
        return "ERR ARG";
    }
    Clip *old = find_clip(store, clip_id);
    if (old == nullptr) {
        return "ERR NOTFOUND";
    }
    record_change(store, ACT_DELETE, *old);
    remove_clip(store, clip_id);
    return "OK " + clip_id;
}
