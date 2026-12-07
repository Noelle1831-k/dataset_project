#include "app.hpp"

using namespace std;

long long energy(const Board &board) {
    long long total = 0;
    vector<Cell> cells = activeCells(board);
    for (size_t i = 0; i < cells.size(); i += 1) {
        total += (long long)(cells[i].r + 1) * (long long)(cells[i].c + 1);
    }
    return total;
}

string evalReport(const Board &board) {
    vector<Cell> cells = activeCells(board);
    int on = (int)cells.size();
    if (on == 0) {
        return "EVAL on=0 energy=0 solvable=1";
    }
    bool found = false;
    solveBoard(board, found);
    int solvable = found ? 1 : 0;
    return "EVAL on=" + to_string(on) + " energy=" + to_string(energy(board)) +
           " solvable=" + to_string(solvable);
}

string statsReport(const Board &board, const History &hist, const Stats &stats) {
    return "STATS presses=" + to_string(stats.presses) +
           " sets=" + to_string(stats.sets) +
           " undos=" + to_string(stats.undos) +
           " solves=" + to_string(stats.solves) +
           " depth=" + to_string(hist.size()) +
           " on=" + to_string(board.onCount());
}
