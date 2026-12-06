#include "app.h"

void recordUndo(State *state, const char *kind, const char *devId,
                const char *vulnId, int cost) {
    if (state->n_undo >= MAX_UNDO) {
        int j = 0;
        while (j + 1 < state->n_undo) {
            state->undo[j] = state->undo[j + 1];
            j += 1;
        }
        state->n_undo -= 1;
    }
    UndoEntry *entry = &state->undo[state->n_undo];
    copyStr(entry->kind, kind);
    copyStr(entry->id, devId);
    copyStr(entry->vid, vulnId);
    entry->cost = cost;
    state->n_undo += 1;
}

const char *undo(State *state) {
    if (state->n_undo == 0) {
        return NULL;
    }
    state->n_undo -= 1;
    UndoEntry *entry = &state->undo[state->n_undo];
    const char *kind = entry->kind;
    if (strcmp(kind, "DEV") == 0) {
        dropDevice(state, entry->id);
    } else if (strcmp(kind, "VULN") == 0) {
        dropVuln(state, entry->vid);
    } else if (strcmp(kind, "PATCH") == 0) {
        Vuln *vuln = findVuln(state, entry->vid);
        if (vuln != NULL) {
            vuln->patched = 0;
            state->budget += entry->cost;
        }
    } else if (strcmp(kind, "ACCESS") == 0) {
        dropLastAttempt(state, entry->id);
    }
    return kind;
}
