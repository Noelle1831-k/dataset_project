#include "app.hpp"

using namespace std;

int neighbourTotal(const Canvas &canvas, int x, int y) {
    int total = getPixel(canvas, x, y);
    total += getPixel(canvas, x - 1, y);
    total += getPixel(canvas, x + 1, y);
    total += getPixel(canvas, x, y - 1);
    total += getPixel(canvas, x, y + 1);
    return total;
}

int morphOnce(Canvas &canvas, bool grow) {
    vector<unsigned char> fresh(static_cast<size_t>(canvas.w * canvas.h), 0);
    int subject = 0;
    for (int y = 0; y < canvas.h; y += 1) {
        for (int x = 0; x < canvas.w; x += 1) {
            int keep = 0;
            int seen = neighbourTotal(canvas, x, y);
            if (grow) {
                keep = seen >= 1 ? 1 : 0;
            } else {
                keep = seen == 5 ? 1 : 0;
            }
            if (keep != 0) {
                fresh[static_cast<size_t>(y * canvas.w + x)] = 1;
                subject += 1;
            }
        }
    }
    canvas.mask.swap(fresh);
    canvas.subject = subject;
    return subject;
}

string cmdSubject(State &state, const string &cid, int x, int y, int rw, int rh) {
    Canvas *canvas = findCanvas(state, cid);
    if (canvas == nullptr) {
        return "NOT_FOUND";
    }
    int right = x + rw;
    int bottom = y + rh;
    if (right > canvas->w || bottom > canvas->h) {
        return "RANGE";
    }
    recordHistory(state, cid);
    int row = y;
    while (row < bottom) {
        int col = x;
        while (col < right) {
            putPixel(*canvas, col, row, 1);
            col += 1;
        }
        row += 1;
    }
    canvas->version += 1;
    return "";
}

string cmdRefine(State &state, const string &cid, const string &mode, int steps) {
    Canvas *canvas = findCanvas(state, cid);
    if (canvas == nullptr) {
        return "NOT_FOUND";
    }
    if (canvas->subject == 0) {
        return "NO_SUBJECT";
    }
    recordHistory(state, cid);
    bool grow = mode == "grow";
    int done = 0;
    while (done < steps) {
        morphOnce(*canvas, grow);
        if (canvas->subject == 0) {
            break;
        }
        if (isFull(*canvas)) {
            break;
        }
        done += 1;
    }
    canvas->version += 1;
    return "";
}

string cmdApply(State &state, const string &cid, const string &color) {
    Canvas *canvas = findCanvas(state, cid);
    if (canvas == nullptr) {
        return "NOT_FOUND";
    }
    if (canvas->subject == 0) {
        return "NO_SUBJECT";
    }
    recordHistory(state, cid);
    canvas->newbg = color;
    canvas->applied = 1;
    canvas->version += 1;
    return "";
}

string cmdDrop(State &state, const string &cid) {
    if (findCanvas(state, cid) == nullptr) {
        return "NOT_FOUND";
    }
    recordHistory(state, cid);
    dropCanvas(state, cid);
    return "";
}
