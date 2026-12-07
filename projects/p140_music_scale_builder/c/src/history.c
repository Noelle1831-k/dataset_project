#include "app.h"

void history_push(State *st, History *hist) {
    if (hist->count >= MAX_HISTORY) {
        for (int index = 1; index < hist->count; index += 1) {
            hist->snapshots[index - 1] = hist->snapshots[index];
        }
        hist->count = MAX_HISTORY - 1;
    }
    hist->snapshots[hist->count] = *st;
    hist->count += 1;
}

int history_undo(State *st, History *hist) {
    if (hist->count == 0) {
        return 0;
    }
    hist->count -= 1;
    *st = hist->snapshots[hist->count];
    return 1;
}

void cmd_undo(State *st, History *hist, const Tokens *t) {
    if (t->ntok != 1) {
        out_err("SYNTAX");
        return;
    }
    if (!history_undo(st, hist)) {
        out_err("EMPTY_HISTORY");
        return;
    }
    printf("OK UNDO %d\n", hist->count);
}
