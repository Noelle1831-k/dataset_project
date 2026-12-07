#include "app.hpp"

#include <algorithm>

using namespace std;

State newStore() {
    State state;
    return state;
}

int canvasCount(const State &state) {
    return static_cast<int>(state.canvases.size());
}

Canvas *findCanvas(State &state, const string &cid) {
    for (size_t i = 0; i < state.canvases.size(); i += 1) {
        if (state.canvases[i].id == cid) {
            return &state.canvases[i];
        }
    }
    return nullptr;
}

const Canvas *findCanvasConst(const State &state, const string &cid) {
    for (size_t i = 0; i < state.canvases.size(); i += 1) {
        if (state.canvases[i].id == cid) {
            return &state.canvases[i];
        }
    }
    return nullptr;
}

Canvas *addCanvas(State &state, const string &cid, int w, int h, const string &bg) {
    Canvas canvas;
    canvas.id = cid;
    canvas.w = w;
    canvas.h = h;
    canvas.bg = bg;
    canvas.newbg = "";
    canvas.mask.assign(static_cast<size_t>(w * h), 0);
    canvas.subject = 0;
    canvas.applied = 0;
    canvas.version = 0;
    state.canvases.push_back(canvas);
    state.ids.push_back(cid);
    return &state.canvases.back();
}

bool dropCanvas(State &state, const string &cid) {
    for (size_t i = 0; i < state.canvases.size(); i += 1) {
        if (state.canvases[i].id == cid) {
            state.canvases.erase(state.canvases.begin() + static_cast<long>(i));
            for (size_t k = 0; k < state.ids.size(); k += 1) {
                if (state.ids[k] == cid) {
                    state.ids.erase(state.ids.begin() + static_cast<long>(k));
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}

void restoreIds(State &state) {
    vector<string> ordered;
    for (size_t i = 0; i < state.canvases.size(); i += 1) {
        ordered.push_back(state.canvases[i].id);
    }
    sort(ordered.begin(), ordered.end());
    state.ids = ordered;
}

int canvasArea(const Canvas &canvas) {
    return canvas.w * canvas.h;
}

int getPixel(const Canvas &canvas, int x, int y) {
    if (x < 0 || y < 0 || x >= canvas.w || y >= canvas.h) {
        return 0;
    }
    return static_cast<int>(canvas.mask[static_cast<size_t>(y * canvas.w + x)]);
}

int putPixel(Canvas &canvas, int x, int y, int value) {
    size_t index = static_cast<size_t>(y * canvas.w + x);
    int old = static_cast<int>(canvas.mask[index]);
    if (old == value) {
        return 0;
    }
    canvas.mask[index] = static_cast<unsigned char>(value);
    if (value != 0) {
        canvas.subject += 1;
        return 1;
    }
    canvas.subject -= 1;
    return -1;
}

int coverageBp(const Canvas &canvas) {
    int area = canvasArea(canvas);
    if (area <= 0) {
        return 0;
    }
    return canvas.subject * 10000 / area;
}

bool isFull(const Canvas &canvas) {
    return canvas.subject >= canvasArea(canvas);
}
