#include "app.h"

void history_clear(History *hist) {
    hist->top = 0;
}

void history_push(History *hist, const State *st) {
    if (hist->top >= MAX_HISTORY) {
        memmove(&hist->snap[0], &hist->snap[1],
                sizeof(State) * (size_t)(MAX_HISTORY - 1));
        hist->top = MAX_HISTORY - 1;
    }
    hist->snap[hist->top] = *st;
    hist->top += 1;
}

int history_undo(History *hist, State *st) {
    if (hist->top == 0) {
        return 0;
    }
    hist->top -= 1;
    *st = hist->snap[hist->top];
    return 1;
}

void cmd_undo(State *st, History *hist, char *tok[], int n) {
    (void)tok;
    if (n != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!history_undo(hist, st)) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    printf("OK UNDO TICK %d\n", st->tick);
}
