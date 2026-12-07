#include "app.h"

void hist_clear(History *hist) {
    hist->count = 0;
}

int hist_push(History *hist, const Game *game) {
    if (hist->count >= MAX_DEPTH) {
        int i = 1;
        while (i < MAX_DEPTH) {
            hist->frames[i - 1] = hist->frames[i];
            i += 1;
        }
        hist->count = MAX_DEPTH - 1;
    }
    game_snapshot(game, &hist->frames[hist->count]);
    hist->count += 1;
    return hist->count;
}

int hist_depth(const History *hist) {
    return hist->count;
}

void cmd_undo(History *hist, Game *game, char *out) {
    if (hist->count < 1) {
        snprintf(out, OUT_CAP, "%s", ERR_EMPTY);
        return;
    }
    hist->count -= 1;
    game_restore(game, &hist->frames[hist->count]);
    snprintf(out, OUT_CAP, "OK UNDO %d", hist->count);
}
