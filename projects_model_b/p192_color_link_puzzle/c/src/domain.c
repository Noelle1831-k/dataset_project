#include "common.h"

Board dom_board(int rows, int cols, int level, int colors) {
    Board board;
    memset(&board, 0, sizeof(board));
    board.rows = rows;
    board.cols = cols;
    board.level = level;
    board.colors = colors;
    board.moves = 6 + level * 2;
    board.target = level * 220;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            board.grid[r][c] = ((r / 2) * 3 + (c / 2) * 5 + level) % colors + 1;
        }
    }
    return board;
}

Board dom_clone(const Board *board) {
    return *board;
}

bool dom_in_bounds(const Board *board, int row, int col) {
    return row >= 0 && row < board->rows && col >= 0 && col < board->cols;
}

int dom_color_at(const Board *board, int row, int col) {
    return dom_in_bounds(board, row, col) ? board->grid[row][col] : 0;
}

int dom_clear_component(Board *board, int row, int col) {
    int color = board->grid[row][col];
    int stack_r[MAX_DIM * MAX_DIM];
    int stack_c[MAX_DIM * MAX_DIM];
    bool seen[MAX_DIM][MAX_DIM] = {{false}};
    int top = 0;
    stack_r[top] = row;
    stack_c[top] = col;
    top += 1;
    seen[row][col] = true;
    int cleared = 0;
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    while (top > 0) {
        top -= 1;
        int cur_r = stack_r[top];
        int cur_c = stack_c[top];
        board->grid[cur_r][cur_c] = 0;
        cleared += 1;
        for (int dir = 0; dir < 4; ++dir) {
            int nr = cur_r + dr[dir];
            int nc = cur_c + dc[dir];
            if (!dom_in_bounds(board, nr, nc)) continue;
            if (!seen[nr][nc] && board->grid[nr][nc] == color) {
                seen[nr][nc] = true;
                stack_r[top] = nr;
                stack_c[top] = nc;
                top += 1;
            }
        }
    }
    return cleared;
}

int dom_empty_count(const Board *board) {
    int total = 0;
    for (int r = 0; r < board->rows; ++r) {
        for (int c = 0; c < board->cols; ++c) {
            if (board->grid[r][c] == 0) total += 1;
        }
    }
    return total;
}

Link dom_link(int seq, int color, int size, int64_t score, int combo) {
    Link link;
    memset(&link, 0, sizeof(link));
    link.seq = seq;
    snprintf(link.id, sizeof(link.id), "C%d", seq);
    link.color = color;
    link.size = size;
    link.score = score;
    link.combo = combo;
    return link;
}
