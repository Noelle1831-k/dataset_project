#include "app.hpp"

using namespace std;

vector<Cell> activeCells(const Board &board) {
    vector<Cell> cells;
    for (int r = 0; r < board.rows; r += 1) {
        for (int c = 0; c < board.cols; c += 1) {
            if (board.cells[r][c] == 1) {
                Cell cell;
                cell.r = r;
                cell.c = c;
                cells.push_back(cell);
            }
        }
    }
    return cells;
}

string countReport(const Board &board) {
    int on = (int)activeCells(board).size();
    int total = board.rows * board.cols;
    return "COUNT on=" + to_string(on) + " off=" + to_string(total - on) +
           " total=" + to_string(total);
}

string rowString(const Board &board, int r) {
    string digits;
    for (int c = 0; c < board.cols; c += 1) {
        digits += to_string(board.cells[r][c]);
    }
    return digits;
}

vector<string> renderState(const Board &board) {
    vector<string> lines;
    lines.push_back("STATE " + to_string(board.rows) + " " + to_string(board.cols));
    for (int r = 0; r < board.rows; r += 1) {
        lines.push_back(rowString(board, r));
    }
    return lines;
}
