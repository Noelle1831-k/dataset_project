#include "common.h"

const char *dom_mode_name(int mode) {
    if (mode == MODE_LUMA) {
        return "LUMA";
    }
    if (mode == MODE_RGB) {
        return "RGB";
    }
    return "MIX";
}

RGB dom_target(int cols, int rows, int index) {
    RGB colour;
    colour.r = (index * 37 + cols * 11) % 256;
    colour.g = (index * 59 + rows * 7) % 256;
    colour.b = (index * 97 + (cols + rows) * 13) % 256;
    return colour;
}

int dom_luma(RGB colour) {
    return (299 * colour.r + 587 * colour.g + 114 * colour.b) / 1000;
}

int dom_delta(RGB target, RGB colour) {
    int dr = target.r - colour.r;
    int dg = target.g - colour.g;
    int db = target.b - colour.b;
    if (dr < 0) {
        dr = -dr;
    }
    if (dg < 0) {
        dg = -dg;
    }
    if (db < 0) {
        db = -db;
    }
    return dr + dg + db;
}

int dom_fit(int mode, RGB target, RGB colour) {
    int channel = 10000 - dom_delta(target, colour) * 10000 / MAX_DELTA;
    int diff = dom_luma(target) - dom_luma(colour);
    int luma = 0;
    if (diff < 0) {
        diff = -diff;
    }
    luma = 10000 - diff * 10000 / 255;
    if (channel < 0) {
        channel = 0;
    }
    if (luma < 0) {
        luma = 0;
    }
    if (mode == MODE_LUMA) {
        return luma;
    }
    if (mode == MODE_MIX) {
        return (luma + channel) / 2;
    }
    return channel;
}

bool dom_valid_grid(int cols, int rows) {
    if (cols < 1 || cols > MAX_SIDE || rows < 1 || rows > MAX_SIDE) {
        return false;
    }
    return cols * rows <= MAX_CELLS;
}
