#include "app.hpp"

void HistoryState::push(const Canvas &canvas) {
    Frame frame;
    frame.width = canvas.width;
    frame.height = canvas.height;
    frame.grid = canvas.grid;
    frames.push_back(frame);
    while (static_cast<int>(frames.size()) > kUndoCap) {
        frames.erase(frames.begin());
    }
}

void HistoryState::clear() {
    frames.clear();
}

int HistoryState::depth() const {
    return static_cast<int>(frames.size());
}

int HistoryState::undo(Canvas &canvas, int steps) {
    int restored = 0;
    while (restored < steps) {
        if (frames.empty()) {
            break;
        }
        Frame frame = frames.back();
        frames.pop_back();
        canvas.width = frame.width;
        canvas.height = frame.height;
        canvas.grid = frame.grid;
        restored += 1;
    }
    return restored;
}
