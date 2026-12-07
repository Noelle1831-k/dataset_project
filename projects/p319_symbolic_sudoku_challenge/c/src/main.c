#include "app.h"

static void fail_code(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_init(Board *board, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        fail_code("BAD_ARGS");
        return;
    }
    Status code = load_puzzle(board, tokens[1]);
    if (code != ST_OK) {
        fail_code(status_name(code));
        return;
    }
    clear_history(board);
    int empties = CELLS - filled_count(board);
    printf("INIT ok givens=%d empties=%d\n", board->givens_count, empties);
}

static void handle_set(Board *board, char tokens[][TOKEN_LEN], int count) {
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count != 4) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    int row = 0;
    int col = 0;
    int symbol = 0;
    if (!parse_coord(tokens[1], &row) || !parse_coord(tokens[2], &col) ||
        !parse_symbol(tokens[3], &symbol)) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    MutationResult result = set_cell(board, row, col, symbol);
    if (result.code != ST_OK) {
        fail_code(status_name((Status)result.code));
        return;
    }
    record_move(board, row, col, result.previous, symbol, 1);
    printf("SET %d %d %d\n", row, col, symbol);
}

static void handle_clear(Board *board, char tokens[][TOKEN_LEN], int count) {
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count != 3) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    int row = 0;
    int col = 0;
    if (!parse_coord(tokens[1], &row) || !parse_coord(tokens[2], &col)) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    MutationResult result = clear_cell(board, row, col);
    if (result.code != ST_OK) {
        fail_code(status_name((Status)result.code));
        return;
    }
    record_move(board, row, col, result.previous, 0, 2);
    printf("CLEAR %d %d %d\n", row, col, result.previous);
}

static void handle_undo(Board *board, char tokens[][TOKEN_LEN], int count) {
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count > 2) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    int amount = 1;
    if (count == 2 && !parse_bounded(tokens[1], 1, 10000, &amount)) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    int undone = undo_moves(board, amount);
    printf("UNDO %d\n", undone);
}

static void handle_hint(Board *board, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count != 1) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    if (is_complete(board)) {
        fail_code("COMPLETE");
        return;
    }
    Hint hint;
    if (!best_hint(board, &hint)) {
        note_invalid(board);
        fail_code("NO_SOLUTION");
        return;
    }
    MutationResult result = place_hint(board, hint.row, hint.col, hint.symbol);
    if (result.code != ST_OK) {
        fail_code(status_name((Status)result.code));
        return;
    }
    record_move(board, hint.row, hint.col, result.previous, hint.symbol, 3);
    printf("HINT %d %d %d\n", hint.row, hint.col, hint.symbol);
}

static void handle_check(Board *board, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count != 1) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    char output[128];
    check_status(board, output, sizeof(output));
    printf("%s\n", output);
}

static void handle_stats(Board *board, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (!board->ready) {
        fail_code("NO_INIT");
        return;
    }
    if (count != 1) {
        note_invalid(board);
        fail_code("BAD_ARGS");
        return;
    }
    char output[512];
    stats_line(board, output, sizeof(output));
    printf("%s\n", output);
}

static bool handle_line(Board *board, char *line) {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count = split_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
        return true;
    }
    command_upper(tokens[0]);
    char *command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        handle_init(board, tokens, count);
    } else if (strcmp(command, "SET") == 0) {
        handle_set(board, tokens, count);
    } else if (strcmp(command, "CLEAR") == 0) {
        handle_clear(board, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(board, tokens, count);
    } else if (strcmp(command, "HINT") == 0) {
        handle_hint(board, tokens, count);
    } else if (strcmp(command, "CHECK") == 0) {
        handle_check(board, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(board, tokens, count);
    } else {
        fail_code("UNKNOWN");
        if (board->ready) {
            board->invalid += 1;
        }
    }
    return true;
}

int main(void) {
    Board board = new_board();
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!handle_line(&board, line)) {
            break;
        }
    }
    return 0;
}
