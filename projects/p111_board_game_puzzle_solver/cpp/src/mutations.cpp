#include "app.hpp"

using namespace std;

string doInit(Board &board, History &hist, Stats &stats, int rows, int cols) {
    if (!dimsOk(rows, cols)) {
        return "ERR DIM";
    }
    board.init(rows, cols);
    hist.clear();
    stats.reset();
    return "OK INIT " + to_string(rows) + " " + to_string(cols);
}

string doSet(Board &board, History &hist, Stats &stats, int r, int c, int value) {
    if (!board.active) {
        return "ERR STATE";
    }
    if (!board.inside(r, c)) {
        return "ERR RANGE";
    }
    if (value < 0 || value > 1) {
        return "ERR VALUE";
    }
    int prev = board.get(r, c);
    board.put(r, c, value);
    hist.recordSet(r, c, prev);
    stats.sets += 1;
    return "OK SET " + to_string(r) + " " + to_string(c) + " " + to_string(value);
}

string doClick(Board &board, History &hist, Stats &stats, int r, int c) {
    if (!board.active) {
        return "ERR STATE";
    }
    if (!board.inside(r, c)) {
        return "ERR RANGE";
    }
    board.press(r, c);
    hist.recordClick(r, c);
    stats.presses += 1;
    return "OK CLICK " + to_string(r) + " " + to_string(c);
}

string doUndo(Board &board, History &hist, Stats &stats) {
    if (!board.active) {
        return "ERR STATE";
    }
    string kind;
    if (!hist.undo(board, kind)) {
        return "ERR EMPTY";
    }
    stats.undos += 1;
    return "OK UNDO " + kind;
}
