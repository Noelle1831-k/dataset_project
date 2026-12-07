#include "app.hpp"

namespace app {

namespace {

Reply makeReply(bool ok, const std::string &text) {
    Reply reply;
    reply.ok = ok;
    reply.text = text;
    return reply;
}

const int NEIGHBORS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

}  // namespace

Reply opInit(Engine &engine, const std::vector<long long> &args) {
    int width = static_cast<int>(args[0]);
    int height = static_cast<int>(args[1]);
    if (!capacityOk(width, height)) {
        return makeReply(false, "ERR RANGE");
    }
    if (!buildCanvas(&engine.canvas, width, height, 1)) {
        return makeReply(false, "ERR RANGE");
    }
    engine.live = true;
    return makeReply(true, "OK INIT " + dimsText(engine.canvas));
}

Reply opSet(Engine &engine, const std::vector<long long> &args) {
    if (!engine.live) {
        return makeReply(false, "ERR NO_CANVAS");
    }
    int x = static_cast<int>(args[0]);
    int y = static_cast<int>(args[1]);
    long long value = args[2];
    if (!inRange(value, 0, 1)) {
        return makeReply(false, "ERR RANGE");
    }
    if (!canvasInside(engine.canvas, x, y)) {
        return makeReply(false, "ERR RANGE");
    }
    canvasPut(engine.canvas, x, y, static_cast<int>(value));
    return makeReply(true, "OK SET");
}

Reply opRect(Engine &engine, const std::vector<long long> &args) {
    if (!engine.live) {
        return makeReply(false, "ERR NO_CANVAS");
    }
    int x1 = static_cast<int>(args[0]);
    int y1 = static_cast<int>(args[1]);
    int x2 = static_cast<int>(args[2]);
    int y2 = static_cast<int>(args[3]);
    long long value = args[4];
    if (!inRange(value, 0, 1)) {
        return makeReply(false, "ERR RANGE");
    }
    if (x1 > x2 || y1 > y2) {
        return makeReply(false, "ERR RANGE");
    }
    if (!canvasInside(engine.canvas, x1, y1) || !canvasInside(engine.canvas, x2, y2)) {
        return makeReply(false, "ERR RANGE");
    }
    int changed = 0;
    for (int y = y1; y <= y2; ++y) {
        for (int x = x1; x <= x2; ++x) {
            if (canvasGet(engine.canvas, x, y) == static_cast<int>(value)) {
                continue;
            }
            canvasPut(engine.canvas, x, y, static_cast<int>(value));
            changed += 1;
        }
    }
    return makeReply(true, "OK RECT " + std::to_string(changed));
}

Reply opFlood(Engine &engine, const std::vector<long long> &args) {
    if (!engine.live) {
        return makeReply(false, "ERR NO_CANVAS");
    }
    int x = static_cast<int>(args[0]);
    int y = static_cast<int>(args[1]);
    long long value = args[2];
    if (!inRange(value, 0, 1)) {
        return makeReply(false, "ERR RANGE");
    }
    if (!canvasInside(engine.canvas, x, y)) {
        return makeReply(false, "ERR RANGE");
    }
    int target = canvasGet(engine.canvas, x, y);
    if (target == static_cast<int>(value)) {
        return makeReply(true, "OK FLOOD 0");
    }
    std::vector<int> stack;
    stack.push_back(x);
    stack.push_back(y);
    canvasPut(engine.canvas, x, y, static_cast<int>(value));
    int changed = 1;
    while (!stack.empty()) {
        int cy = stack.back();
        stack.pop_back();
        int cx = stack.back();
        stack.pop_back();
        for (int d = 0; d < 4; ++d) {
            int nx = cx + NEIGHBORS[d][0];
            int ny = cy + NEIGHBORS[d][1];
            if (!canvasInside(engine.canvas, nx, ny)) {
                continue;
            }
            if (canvasGet(engine.canvas, nx, ny) != target) {
                continue;
            }
            canvasPut(engine.canvas, nx, ny, static_cast<int>(value));
            changed += 1;
            stack.push_back(nx);
            stack.push_back(ny);
        }
    }
    return makeReply(true, "OK FLOOD " + std::to_string(changed));
}

Reply opCrop(Engine &engine, const std::vector<long long> &args) {
    if (!engine.live) {
        return makeReply(false, "ERR NO_CANVAS");
    }
    int x1 = static_cast<int>(args[0]);
    int y1 = static_cast<int>(args[1]);
    int x2 = static_cast<int>(args[2]);
    int y2 = static_cast<int>(args[3]);
    if (x1 > x2 || y1 > y2) {
        return makeReply(false, "ERR RANGE");
    }
    if (!canvasInside(engine.canvas, x1, y1) || !canvasInside(engine.canvas, x2, y2)) {
        return makeReply(false, "ERR RANGE");
    }
    int width = x2 - x1 + 1;
    int height = y2 - y1 + 1;
    Canvas cropped;
    canvasInit(cropped, width, height, 0);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            canvasPut(cropped, x, y, canvasGet(engine.canvas, x1 + x, y1 + y));
        }
    }
    engine.canvas.w = cropped.w;
    engine.canvas.h = cropped.h;
    engine.canvas.cells = cropped.cells;
    return makeReply(true, "OK CROP " + dimsText(engine.canvas));
}

}  // namespace app
