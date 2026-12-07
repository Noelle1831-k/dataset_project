#include "app.hpp"

using namespace std;

void note_invalid(Board &board) {
    board.invalid += 1;
}

MutationResult set_cell(Board &board, int row, int col, int symbol) {
    MutationResult result{E_NO_INIT, 0};
    if (!board.ready) {
        return result;
    }
    if (row < 1 || row > 9 || col < 1 || col > 9 || symbol < 1 || symbol > 9) {
        note_invalid(board);
        result.code = E_RANGE;
        return result;
    }
    int idx = index_of(row, col);
    if (board.givens[idx] != 0) {
        note_invalid(board);
        result.code = E_GIVEN;
        return result;
    }
    if (has_conflict(board.cells, idx, symbol)) {
        note_invalid(board);
        result.code = E_CONFLICT;
        return result;
    }
    result.previous = board.cells[idx];
    board.cells[idx] = symbol;
    board.moves += 1;
    result.code = E_OK;
    return result;
}

MutationResult clear_cell(Board &board, int row, int col) {
    MutationResult result{E_NO_INIT, 0};
    if (!board.ready) {
        return result;
    }
    if (row < 1 || row > 9 || col < 1 || col > 9) {
        note_invalid(board);
        result.code = E_RANGE;
        return result;
    }
    int idx = index_of(row, col);
    if (board.givens[idx] != 0) {
        note_invalid(board);
        result.code = E_GIVEN;
        return result;
    }
    int previous = board.cells[idx];
    if (previous == 0) {
        note_invalid(board);
        result.code = E_EMPTY;
        return result;
    }
    board.cells[idx] = 0;
    board.moves += 1;
    result.previous = previous;
    result.code = E_OK;
    return result;
}

MutationResult place_hint(Board &board, int row, int col, int symbol) {
    MutationResult result{E_NO_INIT, 0};
    if (!board.ready) {
        return result;
    }
    int idx = index_of(row, col);
    if (board.givens[idx] != 0 || board.cells[idx] != 0) {
        note_invalid(board);
        result.code = E_CONFLICT;
        return result;
    }
    result.previous = board.cells[idx];
    board.cells[idx] = symbol;
    board.moves += 1;
    board.hints += 1;
    result.code = E_OK;
    return result;
}
