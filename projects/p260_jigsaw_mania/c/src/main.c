#include "app.h"

typedef struct {
    Board board;
    History history;
    int has_board;
    int errors;
    int commands;
} Engine;

static Engine g_engine;

static void fail(const char *code) {
    g_engine.errors += 1;
    printf("ERR %s\n", code);
}

static void handle_init(const ParsedLine *parsed) {
    int ok_rows = 0;
    int ok_cols = 0;
    int rows = 0;
    int cols = 0;
    if (!expect_count(parsed->argc, 2)) {
        fail("ARGS");
        return;
    }
    rows = parse_positive(parsed->args[0], &ok_rows);
    cols = parse_positive(parsed->args[1], &ok_cols);
    if (!ok_rows || !ok_cols) {
        fail("ARGS");
        return;
    }
    if (rows > BOARD_MAX_ROWS || cols > BOARD_MAX_COLS) {
        fail("RANGE");
        return;
    }
    if (!create_board(&g_engine.board, &g_engine.history, rows, cols)) {
        fail("STATE");
        return;
    }
    g_engine.has_board = 1;
    printf("OK INIT %d\n", rows * cols);
}

static void handle_place(const ParsedLine *parsed) {
    int ok_pid = 0;
    int ok_row = 0;
    int ok_col = 0;
    int ok_rot = 0;
    int pid = 0;
    int row = 0;
    int col = 0;
    int rot = 0;
    char code[16];
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (!expect_count(parsed->argc, 4)) {
        fail("ARGS");
        return;
    }
    pid = parse_positive(parsed->args[0], &ok_pid);
    row = to_int(parsed->args[1], &ok_row);
    col = to_int(parsed->args[2], &ok_col);
    if (!ok_pid || !ok_row || !ok_col || !is_int(parsed->args[3])) {
        fail("ARGS");
        return;
    }
    rot = parse_rotation(parsed->args[3], &ok_rot);
    if (!ok_rot) {
        fail("ROT");
        return;
    }
    if (!do_place(&g_engine.board, &g_engine.history, pid, row, col, rot, code)) {
        fail(code);
        return;
    }
    printf("OK PLACE %d %d %d %d\n", pid, row, col, rot);
}

static void handle_rotate(const ParsedLine *parsed) {
    int ok_pid = 0;
    int ok_delta = 0;
    int pid = 0;
    int delta = 0;
    int next = 0;
    char code[16];
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (!expect_count(parsed->argc, 2)) {
        fail("ARGS");
        return;
    }
    pid = parse_positive(parsed->args[0], &ok_pid);
    if (!ok_pid || !is_int(parsed->args[1])) {
        fail("ARGS");
        return;
    }
    delta = parse_delta(parsed->args[1], &ok_delta);
    if (!ok_delta) {
        fail("ROT");
        return;
    }
    if (!do_rotate(&g_engine.board, &g_engine.history, pid, delta, code)) {
        fail(code);
        return;
    }
    next = g_engine.board.pieces[pid - 1].rot;
    printf("OK ROTATE %d %d\n", pid, next);
}

static void handle_hint(const ParsedLine *parsed) {
    int ok_pid = 0;
    int pid = 0;
    int flag = 0;
    char code[16];
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (!expect_count(parsed->argc, 1)) {
        fail("ARGS");
        return;
    }
    pid = parse_positive(parsed->args[0], &ok_pid);
    if (!ok_pid) {
        fail("ARGS");
        return;
    }
    if (!do_hint(&g_engine.board, &g_engine.history, pid, &flag, code)) {
        fail(code);
        return;
    }
    printf("OK HINT %d %d\n", pid, flag);
}

static void handle_undo(const ParsedLine *parsed) {
    int ok_count = 0;
    int count = 0;
    int reverted = 0;
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (!expect_count(parsed->argc, 1)) {
        fail("ARGS");
        return;
    }
    count = parse_positive(parsed->args[0], &ok_count);
    if (!ok_count) {
        if (is_int(parsed->args[0])) {
            fail("RANGE");
        } else {
            fail("ARGS");
        }
        return;
    }
    reverted = history_replay(&g_engine.board, &g_engine.history, count);
    printf("OK UNDO %d\n", reverted);
}

static void handle_state(const ParsedLine *parsed) {
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (parsed->argc != 0) {
        fail("ARGS");
        return;
    }
    render_board(&g_engine.board);
}

static void handle_stats(const ParsedLine *parsed) {
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (parsed->argc != 0) {
        fail("ARGS");
        return;
    }
    format_stats(&g_engine.board);
}

static void handle_query_slot(const ParsedLine *parsed) {
    int ok_row = 0;
    int ok_col = 0;
    int row = 0;
    int col = 0;
    int owner = 0;
    char code[16];
    if (parsed->argc != 2) {
        fail("ARGS");
        return;
    }
    row = to_int(parsed->args[0], &ok_row);
    col = to_int(parsed->args[1], &ok_col);
    if (!ok_row || !ok_col) {
        fail("ARGS");
        return;
    }
    if (!query_slot(&g_engine.board, row, col, &owner, code)) {
        fail(code);
        return;
    }
    if (owner == 0) {
        printf("OK QUERY SLOT %d %d .\n", row, col);
    } else {
        printf("OK QUERY SLOT %d %d %d\n", row, col, owner);
    }
}

static void handle_query_piece(const ParsedLine *parsed) {
    int ok_pid = 0;
    int pid = 0;
    Piece piece;
    char code[16];
    if (parsed->argc != 1) {
        fail("ARGS");
        return;
    }
    pid = parse_positive(parsed->args[0], &ok_pid);
    if (!ok_pid) {
        fail("ARGS");
        return;
    }
    if (!query_piece(&g_engine.board, pid, &piece, code)) {
        fail(code);
        return;
    }
    printf("OK QUERY PIECE %d %d %d %d %d\n",
           piece.pid, piece.home_r, piece.home_c, piece.rot, piece.placed);
}

static void handle_query_row(const ParsedLine *parsed) {
    int ok_row = 0;
    int row = 0;
    int filled = 0;
    int capacity = 0;
    char code[16];
    if (parsed->argc != 1) {
        fail("ARGS");
        return;
    }
    row = to_int(parsed->args[0], &ok_row);
    if (!ok_row) {
        fail("ARGS");
        return;
    }
    if (!query_row(&g_engine.board, row, &filled, &capacity, code)) {
        fail(code);
        return;
    }
    printf("OK QUERY ROW %d %d/%d\n", row, filled, capacity);
}

static void handle_query_col(const ParsedLine *parsed) {
    int ok_col = 0;
    int col = 0;
    int filled = 0;
    int capacity = 0;
    char code[16];
    if (parsed->argc != 1) {
        fail("ARGS");
        return;
    }
    col = to_int(parsed->args[0], &ok_col);
    if (!ok_col) {
        fail("ARGS");
        return;
    }
    if (!query_col(&g_engine.board, col, &filled, &capacity, code)) {
        fail(code);
        return;
    }
    printf("OK QUERY COL %d %d/%d\n", col, filled, capacity);
}

static void handle_query_misrot(const ParsedLine *parsed) {
    int found[BOARD_MAX_PIECES];
    int count = 0;
    if (parsed->argc != 0) {
        fail("ARGS");
        return;
    }
    count = scan_misrotated(&g_engine.board, found, BOARD_MAX_PIECES);
    if (count == 0) {
        printf("OK QUERY MISROT 0\n");
        return;
    }
    printf("OK QUERY MISROT %d", count);
    for (int i = 0; i < count; i += 1) {
        printf(" %d", found[i]);
    }
    printf("\n");
}

static void handle_query_neigh(const ParsedLine *parsed) {
    int ok_row = 0;
    int ok_col = 0;
    int row = 0;
    int col = 0;
    if (parsed->argc != 2) {
        fail("ARGS");
        return;
    }
    row = to_int(parsed->args[0], &ok_row);
    col = to_int(parsed->args[1], &ok_col);
    if (!ok_row || !ok_col) {
        fail("ARGS");
        return;
    }
    if (board_index(&g_engine.board, row, col) < 0) {
        fail("RANGE");
        return;
    }
    printf("OK QUERY NEIGH %d\n", scan_neighbours(&g_engine.board, row, col));
}

static void handle_query_order(const ParsedLine *parsed) {
    int ordered[BOARD_MAX_PIECES];
    int count = 0;
    if (parsed->argc != 0) {
        fail("ARGS");
        return;
    }
    count = ordered_pieces(&g_engine.board, ordered, BOARD_MAX_PIECES);
    printf("OK QUERY ORDER");
    for (int i = 0; i < count; i += 1) {
        printf(" %d", ordered[i]);
    }
    printf("\n");
}

static void handle_query_top(const ParsedLine *parsed) {
    int ok_limit = 0;
    int limit = 0;
    int kept[BOARD_MAX_PIECES];
    int count = 0;
    if (parsed->argc != 1) {
        fail("ARGS");
        return;
    }
    limit = parse_nonneg(parsed->args[0], &ok_limit);
    if (!ok_limit) {
        fail("ARGS");
        return;
    }
    count = top_k_rotation(&g_engine.board, kept, BOARD_MAX_PIECES, limit);
    if (count == 0) {
        printf("OK QUERY TOP -\n");
        return;
    }
    printf("OK QUERY TOP");
    for (int i = 0; i < count; i += 1) {
        printf(" %d", kept[i]);
    }
    printf("\n");
}

static void handle_query(const ParsedLine *parsed) {
    char kind[16];
    kind[0] = 0;
    ParsedLine rest;
    if (!g_engine.has_board) {
        fail("NOINIT");
        return;
    }
    if (parsed->argc < 1) {
        fail("ARGS");
        return;
    }
    for (int i = 0; i < 15 && parsed->args[0][i] != '\0'; i += 1) {
        char ch = parsed->args[0][i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        kind[i] = ch;
        kind[i + 1 < 16 ? i + 1 : 15] = '\0';
    }
    kind[15] = '\0';
    rest.argc = parsed->argc - 1;
    for (int i = 1; i < parsed->argc && i <= ARG_MAX; i += 1) {
        strcpy(rest.args[i - 1], parsed->args[i]);
    }
    if (strcmp(kind, "SLOT") == 0) {
        handle_query_slot(&rest);
    } else if (strcmp(kind, "PIECE") == 0) {
        handle_query_piece(&rest);
    } else if (strcmp(kind, "CORRECT") == 0) {
        if (rest.argc != 0) {
            fail("ARGS");
        } else {
            printf("OK QUERY CORRECT %d\n", query_correct(&g_engine.board));
        }
    } else if (strcmp(kind, "EMPTY") == 0) {
        if (rest.argc != 0) {
            fail("ARGS");
        } else {
            printf("OK QUERY EMPTY %d\n", query_empty(&g_engine.board));
        }
    } else if (strcmp(kind, "ROW") == 0) {
        handle_query_row(&rest);
    } else if (strcmp(kind, "COL") == 0) {
        handle_query_col(&rest);
    } else if (strcmp(kind, "MISROT") == 0) {
        handle_query_misrot(&rest);
    } else if (strcmp(kind, "NEIGH") == 0) {
        handle_query_neigh(&rest);
    } else if (strcmp(kind, "ORDER") == 0) {
        handle_query_order(&rest);
    } else if (strcmp(kind, "TOP") == 0) {
        handle_query_top(&rest);
    } else {
        fail("BADCMD");
    }
}

static int run_line(const char *line) {
    ParsedLine parsed;
    if (!parse_line(line, &parsed)) {
        return 1;
    }
    g_engine.commands += 1;
    if (strcmp(parsed.cmd, "QUIT") == 0) {
        return 0;
    }
    if (strcmp(parsed.cmd, "INIT") == 0) {
        handle_init(&parsed);
    } else if (strcmp(parsed.cmd, "PLACE") == 0) {
        handle_place(&parsed);
    } else if (strcmp(parsed.cmd, "ROTATE") == 0) {
        handle_rotate(&parsed);
    } else if (strcmp(parsed.cmd, "HINT") == 0) {
        handle_hint(&parsed);
    } else if (strcmp(parsed.cmd, "UNDO") == 0) {
        handle_undo(&parsed);
    } else if (strcmp(parsed.cmd, "STATE") == 0) {
        handle_state(&parsed);
    } else if (strcmp(parsed.cmd, "QUERY") == 0) {
        handle_query(&parsed);
    } else if (strcmp(parsed.cmd, "STATS") == 0) {
        handle_stats(&parsed);
    } else {
        fail("BADCMD");
    }
    return 1;
}

int main(void) {
    char line[1024];
    memset(&g_engine, 0, sizeof(g_engine));
    memset(&g_engine.board, 0, sizeof(Board));
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (!run_line(line)) {
            break;
        }
    }
    board_free(&g_engine.board);
    return 0;
}
