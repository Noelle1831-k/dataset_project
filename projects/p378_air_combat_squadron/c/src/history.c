#include "app.h"

History *history_create(void) {
    History *hist = (History *)malloc(sizeof(History));
    if (hist == NULL) {
        return NULL;
    }
    hist->head = 0;
    hist->count = 0;
    return hist;
}

void history_destroy(History *hist) {
    if (hist != NULL) {
        free(hist);
    }
}

void history_clear(History *hist) {
    hist->head = 0;
    hist->count = 0;
}

void history_push(History *hist, const Squadron *sq) {
    if (hist->count >= HISTORY_LIMIT) {
        hist->head = (hist->head + 1) % HISTORY_LIMIT;
        hist->count = HISTORY_LIMIT - 1;
    }
    int slot = (hist->head + hist->count) % HISTORY_LIMIT;
    hist->snaps[slot] = *sq;
    hist->count += 1;
}

int history_depth(const History *hist) {
    return hist->count;
}

int history_undo(History *hist, Squadron *sq) {
    if (hist->count == 0) {
        return 0;
    }
    int slot = (hist->head + hist->count - 1) % HISTORY_LIMIT;
    *sq = hist->snaps[slot];
    hist->count -= 1;
    return 1;
}

int cmd_undo(Squadron *sq, History *hist) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (!history_undo(hist, sq)) {
        printf("ERR NO_UNDO\n");
        return 0;
    }
    printf("OK UNDO %d %d\n", squadron_count(sq), sq->credits);
    return 0;
}
