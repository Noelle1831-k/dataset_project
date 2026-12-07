#include "app.h"

bool history_init(History *hist) {
    hist->frames = (Board *)malloc(sizeof(Board) * (size_t)HISTORY_CAP);
    hist->top = 0;
    if (hist->frames == NULL) {
        return false;
    }
    return true;
}

void history_free(History *hist) {
    free(hist->frames);
    hist->frames = NULL;
    hist->top = 0;
}

void history_clear(History *hist) {
    hist->top = 0;
}

int history_depth(const History *hist) {
    return hist->top;
}

bool history_push(History *hist, const Board *board) {
    if (hist->top >= HISTORY_CAP) {
        int i = 1;
        while (i < HISTORY_CAP) {
            copy_state(&hist->frames[i - 1], &hist->frames[i]);
            i += 1;
        }
        hist->top = HISTORY_CAP - 1;
    }
    copy_state(&hist->frames[hist->top], board);
    hist->top += 1;
    return true;
}

bool history_pop(History *hist, Board *out) {
    if (hist->top <= 0) {
        return false;
    }
    hist->top -= 1;
    copy_state(out, &hist->frames[hist->top]);
    return true;
}

void history_undo(History *hist, Board *board, char *out, size_t cap) {
    Board snap;
    if (!history_pop(hist, &snap)) {
        snprintf(out, cap, "ERR UNDO_EMPTY");
        return;
    }
    copy_state(board, &snap);
    board->undos = snap.undos + 1;
    snprintf(out, cap, "OK UNDO %d %d %d", board->turn, board->energy,
             board->score);
}
