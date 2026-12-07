#include "common.h"

static int mark_index(const Clip *clip, int64_t frame, bool *found) {
    int lo = 0;
    int hi = clip->mark_count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (clip->marks[mid].frame == frame) {
            *found = true;
            return mid;
        }
        if (clip->marks[mid].frame < frame) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    *found = false;
    return lo;
}

static bool mark_reserve(Clip *clip, int need) {
    if (need <= clip->mark_cap) {
        return true;
    }
    int cap = clip->mark_cap;
    while (cap < need) {
        cap *= 2;
    }
    Mark *grown = (Mark *)realloc(clip->marks, sizeof(Mark) * (size_t)cap);
    if (grown == NULL) {
        return false;
    }
    clip->marks = grown;
    clip->mark_cap = cap;
    return true;
}

bool dom_registration_ok(int64_t frames, int64_t duration_ms) {
    return frames >= 1 && frames <= DOM_MAX_FRAMES && duration_ms >= 0 &&
           duration_ms <= DOM_MAX_DURATION_MS;
}

bool dom_clip_init(Clip *clip, const char *id, int64_t frames, int64_t duration_ms) {
    memset(clip, 0, sizeof(*clip));
    lex_copy(clip->id, sizeof(clip->id), id);
    clip->frames = frames;
    clip->duration_ms = duration_ms;
    clip->mark_cap = 8;
    clip->marks = (Mark *)malloc(sizeof(Mark) * (size_t)clip->mark_cap);
    return clip->marks != NULL;
}

void dom_clip_free(Clip *clip) {
    free(clip->marks);
    clip->marks = NULL;
    clip->mark_count = 0;
    clip->mark_cap = 0;
    clip->motion_sum = 0;
}

bool dom_apply_mark(Clip *clip, int64_t frame, int64_t bps, bool *had_prev, int64_t *prev) {
    bool found = false;
    int index = mark_index(clip, frame, &found);
    *had_prev = found;
    *prev = 0;
    if (found) {
        *prev = clip->marks[index].bps;
        clip->motion_sum -= clip->marks[index].bps;
        clip->marks[index].bps = bps;
    } else {
        if (!mark_reserve(clip, clip->mark_count + 1)) {
            return false;
        }
        memmove(&clip->marks[index + 1], &clip->marks[index],
                sizeof(Mark) * (size_t)(clip->mark_count - index));
        clip->marks[index].frame = frame;
        clip->marks[index].bps = bps;
        clip->mark_count += 1;
    }
    clip->motion_sum += bps;
    return true;
}

bool dom_clear_mark(Clip *clip, int64_t frame, bool *had_prev, int64_t *prev) {
    bool found = false;
    int index = mark_index(clip, frame, &found);
    *had_prev = found;
    *prev = 0;
    if (!found) {
        return true;
    }
    *prev = clip->marks[index].bps;
    clip->motion_sum -= clip->marks[index].bps;
    memmove(&clip->marks[index], &clip->marks[index + 1],
            sizeof(Mark) * (size_t)(clip->mark_count - index - 1));
    clip->mark_count -= 1;
    return true;
}

bool dom_consistent(const Clip *clip) {
    int64_t total = 0;
    for (int i = 0; i < clip->mark_count; ++i) {
        total += clip->marks[i].bps;
    }
    return total == clip->motion_sum;
}

const char *dom_label(StatusCode status) {
    if (status == ST_OK) {
        return "OK";
    }
    if (status == ST_BAD_ARG) {
        return "BAD_ARG";
    }
    if (status == ST_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    return "UNKNOWN";
}
