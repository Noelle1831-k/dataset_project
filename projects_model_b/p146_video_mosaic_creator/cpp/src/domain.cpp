#include "common.hpp"

using namespace std;
using namespace engine;

Clip engine::makeClip(const string &clipId, i64 durationMs, i64 motion, const string &tag) {
    Clip clip;
    clip.id = clipId;
    clip.durationMs = durationMs;
    clip.motion = motion;
    clip.tag = tag;
    return clip;
}

i64 engine::capacity(i64 rows, i64 cols) {
    return rows * cols;
}

i64 engine::effectiveMs(i64 durationMs, i64 speedBp) {
    return (durationMs * SPEED_UNIT) / speedBp;
}

i64 engine::average(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

string engine::motionBand(i64 motion) {
    if (motion >= 700) {
        return "high";
    }
    if (motion >= 300) {
        return "mid";
    }
    return "low";
}

bool engine::fitsGrid(i64 rows, i64 cols) {
    if (rows < MIN_GRID || rows > MAX_GRID) {
        return false;
    }
    if (cols < MIN_GRID || cols > MAX_GRID) {
        return false;
    }
    return capacity(rows, cols) <= MAX_CELLS;
}
