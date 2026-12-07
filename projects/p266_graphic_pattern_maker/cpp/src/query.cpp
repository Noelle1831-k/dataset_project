#include "app.hpp"

void sourcePoint(int tx, int ty, int sw, int sh, int rot, int &sx, int &sy) {
    if (rot == 0) {
        sx = tx;
        sy = ty;
        return;
    }
    if (rot == 90) {
        sx = ty;
        sy = sh - 1 - tx;
        return;
    }
    if (rot == 180) {
        sx = sw - 1 - tx;
        sy = sh - 1 - ty;
        return;
    }
    sx = sw - 1 - ty;
    sy = tx;
    return;
}

void patternExtent(const Pattern &pattern, int scale, int rot, int &bw, int &bh) {
    int sw = pattern.width * scale;
    int sh = pattern.height * scale;
    if (rot == 90 || rot == 270) {
        bw = sh;
        bh = sw;
        return;
    }
    bw = sw;
    bh = sh;
}

int sampleTransformed(const Pattern &pattern, int tx, int ty, int scale, int rot) {
    int sw = pattern.width * scale;
    int sh = pattern.height * scale;
    int sx = 0;
    int sy = 0;
    sourcePoint(tx, ty, sw, sh, rot, sx, sy);
    if (sx < 0 || sy < 0 || sx >= sw || sy >= sh) {
        return 0;
    }
    int px = sx / scale;
    int py = sy / scale;
    return pattern.cell(px, py);
}

bool pixelValue(const Canvas *canvas, long long x, long long y, int &value) {
    if (canvas == nullptr) {
        return false;
    }
    if (!insideLL(canvas, x, y)) {
        return false;
    }
    value = canvas->get(static_cast<int>(x), static_cast<int>(y));
    return true;
}
