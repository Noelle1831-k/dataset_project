#include "app.hpp"

int blend(int oldValue, int color, int opacity) {
    int keep = 100 - opacity;
    return (oldValue * keep + color * opacity) / 100;
}

std::string applyPattern(Canvas *canvas, PatternLibrary &library, History &history,
                         const std::string &name, long long x, long long y,
                         long long scale, long long rot, long long opacity) {
    if (canvas == nullptr) {
        return "NOINIT";
    }
    const Pattern *pattern = library.find(name);
    if (pattern == nullptr) {
        return "NOPATTERN";
    }
    if (!inRange(scale, 1, 4)) {
        return "VALUE";
    }
    if (!validRotation(rot)) {
        return "VALUE";
    }
    if (!inRange(opacity, 0, 100)) {
        return "VALUE";
    }
    if (!insideLL(canvas, x, y)) {
        return "BOUNDS";
    }
    int bw = 0;
    int bh = 0;
    patternExtent(*pattern, static_cast<int>(scale), static_cast<int>(rot), bw, bh);
    history.push(canvas->cloneCells());
    int anchorX = static_cast<int>(x);
    int anchorY = static_cast<int>(y);
    for (int ty = 0; ty < bh; ty += 1) {
        for (int tx = 0; tx < bw; tx += 1) {
            int color = sampleTransformed(*pattern, tx, ty, static_cast<int>(scale),
                                          static_cast<int>(rot));
            if (color == 0) {
                continue;
            }
            int gx = anchorX + tx;
            int gy = anchorY + ty;
            if (!canvas->inside(gx, gy)) {
                continue;
            }
            int oldValue = canvas->get(gx, gy);
            canvas->put(gx, gy, blend(oldValue, color, static_cast<int>(opacity)));
        }
    }
    return "";
}

std::string fillRect(Canvas *canvas, History &history, long long x0, long long y0,
                     long long x1, long long y1, long long color) {
    if (canvas == nullptr) {
        return "NOINIT";
    }
    if (!validColor(color)) {
        return "VALUE";
    }
    if (!insideLL(canvas, x0, y0)) {
        return "BOUNDS";
    }
    if (!insideLL(canvas, x1, y1)) {
        return "BOUNDS";
    }
    if (x0 > x1 || y0 > y1) {
        return "BOUNDS";
    }
    history.push(canvas->cloneCells());
    int left = static_cast<int>(x0);
    int top = static_cast<int>(y0);
    int right = static_cast<int>(x1);
    int bottom = static_cast<int>(y1);
    int value = static_cast<int>(color);
    for (int y = top; y <= bottom; y += 1) {
        for (int x = left; x <= right; x += 1) {
            canvas->put(x, y, value);
        }
    }
    return "";
}
