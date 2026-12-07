#include "common.h"

Clip dom_make_clip(const char *id, int64_t duration_ms, int64_t motion, const char *tag) {
    Clip clip;
    memset(&clip, 0, sizeof(clip));
    snprintf(clip.id, sizeof(clip.id), "%s", id);
    clip.duration_ms = duration_ms;
    clip.motion = motion;
    snprintf(clip.tag, sizeof(clip.tag), "%s", tag);
    return clip;
}

int64_t dom_capacity(int64_t rows, int64_t cols) {
    return rows * cols;
}

int64_t dom_effective_ms(int64_t duration_ms, int64_t speed_bp) {
    return (duration_ms * SPEED_UNIT) / speed_bp;
}

int64_t dom_average(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

const char *dom_motion_band(int64_t motion) {
    if (motion >= 700) {
        return "high";
    }
    if (motion >= 300) {
        return "mid";
    }
    return "low";
}

bool dom_fits_grid(int64_t rows, int64_t cols) {
    if (rows < MIN_GRID || rows > MAX_GRID) {
        return false;
    }
    if (cols < MIN_GRID || cols > MAX_GRID) {
        return false;
    }
    return dom_capacity(rows, cols) <= MAX_CELLS;
}
