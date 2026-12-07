#include "app.h"

void history_clear(History *hist) {
    hist->count = 0;
}

void history_record(History *hist, const Snapshot *snap) {
    if (hist->count >= HISTORY_LIMIT) {
        for (int i = 1; i < HISTORY_LIMIT; ++i) {
            hist->frames[i - 1] = hist->frames[i];
        }
        hist->count = HISTORY_LIMIT - 1;
    }
    hist->frames[hist->count] = *snap;
    hist->count += 1;
}

void history_undo(History *hist, Festival *state, char *line, int cap) {
    if (hist->count == 0) {
        snprintf(line, (size_t)cap, "ERR E_UNDO");
        return;
    }
    hist->count -= 1;
    Snapshot snap = hist->frames[hist->count];
    restore_snapshot(state, &snap);
    snprintf(line, (size_t)cap, "OK undo day=%lld bookings=%d",
             state->day, state->count);
}
