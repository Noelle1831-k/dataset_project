#include "common.h"

void dom_init(Board *board, int width, int height, Pos start, Pos exit_pos) {
    board->width = width;
    board->height = height;
    board->start = start;
    board->exit_pos = exit_pos;
    board->player = start;
    strcpy(board->status, "ONGOING");
    board->moves = 0;
    board->pushes = 0;
    board->undos = 0;
    board->shifts = 0;
}

void dom_clone(const Board *src, Board *dst) {
    *dst = *src;
}

int dom_in_bounds(const Board *board, int row, int col) {
    return row >= 0 && row < board->height && col >= 0 && col < board->width;
}

int dom_direction(const char *text, Pos *delta) {
    char key[16];
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(key)) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        key[i] = (char)toupper((unsigned char)text[i]);
    }
    key[length] = '\0';
    if (strcmp(key, "U") == 0 || strcmp(key, "UP") == 0) {
        delta->row = -1; delta->col = 0; return 1;
    }
    if (strcmp(key, "D") == 0 || strcmp(key, "DOWN") == 0) {
        delta->row = 1; delta->col = 0; return 1;
    }
    if (strcmp(key, "L") == 0 || strcmp(key, "LEFT") == 0) {
        delta->row = 0; delta->col = -1; return 1;
    }
    if (strcmp(key, "R") == 0 || strcmp(key, "RIGHT") == 0) {
        delta->row = 0; delta->col = 1; return 1;
    }
    return 0;
}

void dom_snap(Board *board) {
    if (board->player.row == board->exit_pos.row &&
        board->player.col == board->exit_pos.col) {
        strcpy(board->status, "ESCAPED");
    } else {
        strcpy(board->status, "ONGOING");
    }
}

int dom_distance(const Board *board) {
    int dr = board->player.row - board->exit_pos.row;
    int dc = board->player.col - board->exit_pos.col;
    if (dr < 0) dr = -dr;
    if (dc < 0) dc = -dc;
    return dr + dc;
}

const char *dom_validate(const Board *board, int row, int col) {
    if (!dom_in_bounds(board, row, col)) {
        return "BOUNDS";
    }
    if (row == board->start.row && col == board->start.col) {
        return "START_OCCUPIED";
    }
    if (row == board->exit_pos.row && col == board->exit_pos.col) {
        return "EXIT_OCCUPIED";
    }
    return NULL;
}
