#include "app.h"

void history_push(History *hist, const State *st, const char *label) {
    State *copy = (State *)malloc(sizeof(State));
    if (copy == NULL) {
        return;
    }
    state_copy(copy, st);
    if (hist->count == STACK_LIMIT) {
        free(hist->entries[0].saved);
        for (int i = 1; i < STACK_LIMIT; i++) {
            hist->entries[i - 1] = hist->entries[i];
        }
        hist->count = STACK_LIMIT - 1;
    }
    strncpy(hist->entries[hist->count].label, label, 7);
    hist->entries[hist->count].label[7] = '\0';
    hist->entries[hist->count].saved = copy;
    hist->count++;
}

int history_undo(State *st, History *hist, char *label_out) {
    if (hist->count == 0) {
        return 0;
    }
    hist->count--;
    Entry *entry = &hist->entries[hist->count];
    state_restore(st, entry->saved);
    strcpy(label_out, entry->label);
    free(entry->saved);
    entry->saved = NULL;
    return 1;
}

void history_clear(History *hist) {
    for (int i = 0; i < hist->count; i++) {
        free(hist->entries[i].saved);
        hist->entries[i].saved = NULL;
    }
    hist->count = 0;
}
