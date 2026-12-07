#include "app.h"

void clear_history(Board *board) {
    board->history_count = 0;
}

void record_move(Board *board, int row, int col, int previous, int current, int kind) {
    if (board->history_count >= MAX_HISTORY) {
        memmove(&board->history[0], &board->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Move));
        board->history_count -= 1;
    }
    Move *move = &board->history[board->history_count];
    move->idx = index_of(row, col);
    move->previous = previous;
    move->current = current;
    move->kind = kind;
    board->history_count += 1;
}

int undo_moves(Board *board, int count) {
    int done = 0;
    while (done < count && board->history_count > 0) {
        board->history_count -= 1;
        Move *move = &board->history[board->history_count];
        board->cells[move->idx] = move->previous;
        board->undos += 1;
        done += 1;
    }
    return done;
}
