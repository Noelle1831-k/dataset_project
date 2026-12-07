#include "app.hpp"

using namespace std;

Board new_board(void) {
    Board board;
    board.cells.assign(CELLS, 0);
    board.givens.assign(CELLS, 0);
    board.ready = false;
    board.givens_count = 0;
    board.moves = 0;
    board.invalid = 0;
    board.hints = 0;
    board.undos = 0;
    return board;
}

void reset_board(Board &board) {
    board.cells.assign(CELLS, 0);
    board.givens.assign(CELLS, 0);
    board.ready = false;
    board.givens_count = 0;
    board.moves = 0;
    board.invalid = 0;
    board.hints = 0;
    board.undos = 0;
    board.history.clear();
}

int index_of(int row, int col) {
    return (row - 1) * SIZE + (col - 1);
}

int count_conflicts(const vector<int> &cells) {
    int total = 0;
    for (int start = 0; start < CELLS; start += SIZE) {
        for (int left = 0; left < SIZE; left += 1) {
            int value = cells[start + left];
            if (value == 0) {
                continue;
            }
            for (int right = left + 1; right < SIZE; right += 1) {
                if (cells[start + right] == value) {
                    total += 1;
                }
            }
        }
    }
    for (int col = 0; col < SIZE; col += 1) {
        for (int top = 0; top < SIZE; top += 1) {
            int value = cells[top * SIZE + col];
            if (value == 0) {
                continue;
            }
            for (int bottom = top + 1; bottom < SIZE; bottom += 1) {
                if (cells[bottom * SIZE + col] == value) {
                    total += 1;
                }
            }
        }
    }
    for (int box_row = 0; box_row < SIZE; box_row += 3) {
        for (int box_col = 0; box_col < SIZE; box_col += 3) {
            for (int a = 0; a < 9; a += 1) {
                int row_a = box_row + a / 3;
                int col_a = box_col + a % 3;
                int value = cells[row_a * SIZE + col_a];
                if (value == 0) {
                    continue;
                }
                for (int b = a + 1; b < 9; b += 1) {
                    int row_b = box_row + b / 3;
                    int col_b = box_col + b % 3;
                    if (cells[row_b * SIZE + col_b] == value) {
                        total += 1;
                    }
                }
            }
        }
    }
    return total;
}

string load_puzzle(Board &board, const string &text) {
    if (static_cast<int>(text.size()) != CELLS) {
        return "BAD_PUZZLE";
    }
    vector<int> parsed(CELLS, 0);
    vector<char> given(CELLS, 0);
    for (int i = 0; i < CELLS; i += 1) {
        char ch = text[i];
        if (ch == '.' || ch == '0') {
            parsed[i] = 0;
            given[i] = 0;
        } else if (ch >= '1' && ch <= '9') {
            parsed[i] = ch - '0';
            given[i] = 1;
        } else {
            return "BAD_PUZZLE";
        }
    }
    if (count_conflicts(parsed) > 0) {
        return "INIT_CONFLICT";
    }
    reset_board(board);
    board.cells = parsed;
    board.givens = given;
    for (int i = 0; i < CELLS; i += 1) {
        if (given[i] != 0) {
            board.givens_count += 1;
        }
    }
    board.ready = true;
    return "OK";
}

int filled_count(const Board &board) {
    int total = 0;
    for (int i = 0; i < CELLS; i += 1) {
        if (board.cells[i] != 0) {
            total += 1;
        }
    }
    return total;
}
