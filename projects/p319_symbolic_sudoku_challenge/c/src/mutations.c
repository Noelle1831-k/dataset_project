#include "app.h"

static MutationResult result_of(Status code, int previous) {
    MutationResult result;
    result.code = (int)code;
    result.previous = previous;
    return result;
}

void note_invalid(Board *board) {
    board->invalid += 1;
}

MutationResult set_cell(Board *board, int row, int col, int symbol) {
    if (!board->ready) {
        return result_of(ST_NO_INIT, 0);
    }
    if (row < 1 || row > 9 || col < 1 || col > 9 || symbol < 1 || symbol > 9) {
        note_invalid(board);
        return result_of(ST_RANGE, 0);
    }
    int idx = index_of(row, col);
    if (board->givens[idx]) {
        note_invalid(board);
        return result_of(ST_GIVEN, 0);
    }
    if (has_conflict(board->cells, idx, symbol)) {
        note_invalid(board);
        return result_of(ST_CONFLICT, 0);
    }
    int previous = board->cells[idx];
    board->cells[idx] = symbol;
    board->moves += 1;
    return result_of(ST_OK, previous);
}

MutationResult clear_cell(Board *board, int row, int col) {
    if (!board->ready) {
        return result_of(ST_NO_INIT, 0);
    }
    if (row < 1 || row > 9 || col < 1 || col > 9) {
        note_invalid(board);
        return result_of(ST_RANGE, 0);
    }
    int idx = index_of(row, col);
    if (board->givens[idx]) {
        note_invalid(board);
        return result_of(ST_GIVEN, 0);
    }
    int previous = board->cells[idx];
    if (previous == 0) {
        note_invalid(board);
        return result_of(ST_EMPTY, 0);
    }
    board->cells[idx] = 0;
    board->moves += 1;
    return result_of(ST_OK, previous);
}

MutationResult place_hint(Board *board, int row, int col, int symbol) {
    if (!board->ready) {
        return result_of(ST_NO_INIT, 0);
    }
    int idx = index_of(row, col);
    if (board->givens[idx] || board->cells[idx] != 0) {
        note_invalid(board);
        return result_of(ST_CONFLICT, 0);
    }
    int previous = board->cells[idx];
    board->cells[idx] = symbol;
    board->moves += 1;
    board->hints += 1;
    return result_of(ST_OK, previous);
}
