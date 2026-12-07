#include "app.hpp"

using namespace std;

void clear_history(Board &board) {
    board.history.clear();
}

void record_move(Board &board, int row, int col, int previous, int current,
                 const string &kind) {
    if (static_cast<int>(board.history.size()) >= MAX_HISTORY) {
        board.history.erase(board.history.begin());
    }
    Move move;
    move.idx = index_of(row, col);
    move.previous = previous;
    move.current = current;
    move.kind = kind;
    board.history.push_back(move);
}

int undo_moves(Board &board, int count) {
    int done = 0;
    while (done < count && !board.history.empty()) {
        Move move = board.history.back();
        board.history.pop_back();
        board.cells[move.idx] = move.previous;
        board.undos += 1;
        done += 1;
    }
    return done;
}
