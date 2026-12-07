#include "app.hpp"

#include <iostream>

using namespace std;

static void fail(const string &code) {
    cout << "ERR " << code << '\n';
}

static void handle_init(Board &board, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        fail(E_BAD_ARGS);
        return;
    }
    string code = load_puzzle(board, tokens[1]);
    if (code != E_OK) {
        fail(code);
        return;
    }
    clear_history(board);
    int empties = CELLS - filled_count(board);
    cout << "INIT ok givens=" << board.givens_count
         << " empties=" << empties << '\n';
}

static void handle_set(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() != 4) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    int row = 0;
    int col = 0;
    int symbol = 0;
    if (!parse_coord(tokens[1], row) || !parse_coord(tokens[2], col) ||
        !parse_symbol(tokens[3], symbol)) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    MutationResult result = set_cell(board, row, col, symbol);
    if (result.code != E_OK) {
        fail(result.code);
        return;
    }
    record_move(board, row, col, result.previous, symbol, "set");
    cout << "SET " << row << ' ' << col << ' ' << symbol << '\n';
}

static void handle_clear(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() != 3) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    int row = 0;
    int col = 0;
    if (!parse_coord(tokens[1], row) || !parse_coord(tokens[2], col)) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    MutationResult result = clear_cell(board, row, col);
    if (result.code != E_OK) {
        fail(result.code);
        return;
    }
    record_move(board, row, col, result.previous, 0, "clear");
    cout << "CLEAR " << row << ' ' << col << ' ' << result.previous << '\n';
}

static void handle_undo(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() > 2) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    int count = 1;
    if (tokens.size() == 2) {
        if (!parse_bounded(tokens[1], 1, 10000, count)) {
            note_invalid(board);
            fail(E_BAD_ARGS);
            return;
        }
    }
    int undone = undo_moves(board, count);
    cout << "UNDO " << undone << '\n';
}

static void handle_hint(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() != 1) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    if (is_complete(board)) {
        fail(E_COMPLETE);
        return;
    }
    Hint hint;
    if (!best_hint(board, hint)) {
        note_invalid(board);
        fail(E_NO_SOLUTION);
        return;
    }
    MutationResult result = place_hint(board, hint.row, hint.col, hint.symbol);
    if (result.code != E_OK) {
        fail(result.code);
        return;
    }
    record_move(board, hint.row, hint.col, result.previous, hint.symbol, "hint");
    cout << "HINT " << hint.row << ' ' << hint.col << ' ' << hint.symbol << '\n';
}

static void handle_check(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() != 1) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    cout << check_status(board) << '\n';
}

static void handle_stats(Board &board, const vector<string> &tokens) {
    if (!board.ready) {
        fail(E_NO_INIT);
        return;
    }
    if (tokens.size() != 1) {
        note_invalid(board);
        fail(E_BAD_ARGS);
        return;
    }
    cout << stats_line(board) << '\n';
}

static bool handle(Board &board, const vector<string> &tokens) {
    string command = command_name(tokens);
    if (command == "QUIT") {
        return false;
    }
    if (command == "INIT") {
        handle_init(board, tokens);
    } else if (command == "SET") {
        handle_set(board, tokens);
    } else if (command == "CLEAR") {
        handle_clear(board, tokens);
    } else if (command == "UNDO") {
        handle_undo(board, tokens);
    } else if (command == "HINT") {
        handle_hint(board, tokens);
    } else if (command == "CHECK") {
        handle_check(board, tokens);
    } else if (command == "STATS") {
        handle_stats(board, tokens);
    } else {
        fail("UNKNOWN");
        if (board.ready) {
            board.invalid += 1;
        }
    }
    return true;
}

int main(void) {
    Board board = new_board();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!handle(board, tokens)) {
            break;
        }
    }
    return 0;
}
