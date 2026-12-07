#include "common.hpp"

using namespace std;
using namespace engine;

Canvas engine::dom_canvas(const string &canvas_id, int width, int height, int background) {
    if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
        throw EngineError("RANGE");
    }
    if (background < 0 || background > MAX_COLOR) {
        throw EngineError("RANGE");
    }
    Canvas canvas;
    canvas.canvas_id = canvas_id;
    canvas.width = width;
    canvas.height = height;
    canvas.background = background;
    return canvas;
}

bool engine::dom_fits(const Canvas &canvas, int x, int y, int w, int h) {
    return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
           x + w <= canvas.width && y + h <= canvas.height;
}

Placement engine::dom_placement(const Canvas &canvas, const string &image_id,
                                int x, int y, int w, int h) {
    if (!dom_fits(canvas, x, y, w, h)) {
        throw EngineError("RANGE");
    }
    Placement placement;
    placement.image_id = image_id;
    placement.x = x;
    placement.y = y;
    placement.w = w;
    placement.h = h;
    return placement;
}

int engine::dom_rotation(int value) {
    if (value != 0 && value != 90 && value != 180 && value != 270) {
        throw EngineError("ARG");
    }
    return value;
}
