#include "app.h"

int history_depth(const History *hist) {
    return hist->count;
}

void history_record(History *hist, const char *label, State *owned_snapshot) {
    if (owned_snapshot == NULL) {
        return;
    }
    if (hist->count >= MAX_HISTORY) {
        free(hist->entries[0].snap);
        int i = 0;
        while (i + 1 < hist->count) {
            hist->entries[i] = hist->entries[i + 1];
            i += 1;
        }
        hist->count -= 1;
    }
    HistoryEntry *entry = &hist->entries[hist->count];
    copy_text(entry->label, sizeof(entry->label), label);
    entry->snap = owned_snapshot;
    hist->count += 1;
}

int history_undo(History *hist, State *state) {
    if (hist->count == 0) {
        printf("ERR NO_UNDO\n");
        return 0;
    }
    hist->count -= 1;
    HistoryEntry *entry = &hist->entries[hist->count];
    memcpy(state, entry->snap, sizeof(State));
    free(entry->snap);
    entry->snap = NULL;
    printf("OK UNDO %s\n", entry->label);
    printf("STATE events=%d players=%d games=%d\n",
           state->event_count, state->player_count, state->game_count);
    return 1;
}
