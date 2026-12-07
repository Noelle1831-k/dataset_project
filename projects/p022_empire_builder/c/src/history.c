#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
}

void history_clear(History *hist) {
    hist->count = 0;
}

int history_depth(const History *hist) {
    return hist->count;
}

void history_push(History *hist, const Empire *emp) {
    if (hist->count == HISTORY_MAX) {
        for (int i = 1; i < HISTORY_MAX; i++) {
            hist->frames[i - 1] = hist->frames[i];
        }
        hist->count = HISTORY_MAX - 1;
    }
    empire_capture(emp, &hist->frames[hist->count]);
    hist->count += 1;
}

int history_undo(History *hist, Empire *emp) {
    if (hist->count == 0) {
        return -1;
    }
    hist->count -= 1;
    empire_restore(emp, &hist->frames[hist->count]);
    return hist->count;
}
