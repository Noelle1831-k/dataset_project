#include "app.hpp"

namespace app {

void canvasInit(Canvas &canvas, int width, int height, int fill) {
    canvas.w = width;
    canvas.h = height;
    canvas.cells.assign(static_cast<std::size_t>(width) * height, fill);
}

int canvasIndex(const Canvas &canvas, int x, int y) {
    return y * canvas.w + x;
}

int canvasGet(const Canvas &canvas, int x, int y) {
    return canvas.cells[static_cast<std::size_t>(canvasIndex(canvas, x, y))];
}

void canvasPut(Canvas &canvas, int x, int y, int value) {
    canvas.cells[static_cast<std::size_t>(canvasIndex(canvas, x, y))] = value;
}

bool canvasInside(const Canvas &canvas, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x >= canvas.w || y >= canvas.h) {
        return false;
    }
    return true;
}

int canvasArea(const Canvas &canvas) {
    return canvas.w * canvas.h;
}

bool buildCanvas(Canvas *out, int width, int height, int fill) {
    if (!capacityOk(width, height)) {
        return false;
    }
    canvasInit(*out, width, height, fill);
    return true;
}

std::string dimsText(const Canvas &canvas) {
    return std::to_string(canvas.w) + " " + std::to_string(canvas.h);
}

Snapshot captureCanvas(const Canvas &canvas) {
    Snapshot snap;
    snap.has_canvas = true;
    snap.w = canvas.w;
    snap.h = canvas.h;
    snap.cells = canvas.cells;
    return snap;
}

Snapshot emptySnapshot() {
    Snapshot snap;
    snap.has_canvas = false;
    snap.w = 0;
    snap.h = 0;
    return snap;
}

void restoreCanvas(Engine &engine, const Snapshot &snap) {
    engine.live = snap.has_canvas;
    if (snap.has_canvas) {
        engine.canvas.w = snap.w;
        engine.canvas.h = snap.h;
        engine.canvas.cells = snap.cells;
        return;
    }
    engine.canvas.w = 0;
    engine.canvas.h = 0;
    engine.canvas.cells.clear();
}

std::vector<int> rowCounts(const Canvas &canvas) {
    std::vector<int> rows;
    for (int y = 0; y < canvas.h; ++y) {
        int total = 0;
        int base = y * canvas.w;
        for (int x = 0; x < canvas.w; ++x) {
            if (canvas.cells[static_cast<std::size_t>(base + x)] == 1) {
                total += 1;
            }
        }
        rows.push_back(total);
    }
    return rows;
}

int countValue(const Canvas &canvas, int value) {
    int total = 0;
    for (std::size_t i = 0; i < canvas.cells.size(); ++i) {
        if (canvas.cells[i] == value) {
            total += 1;
        }
    }
    return total;
}

}  // namespace app
