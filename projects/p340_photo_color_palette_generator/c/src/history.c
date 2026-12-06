#include "app.h"

static bool grow_history(Store *state) {
    if (state->history_count < state->history_cap) {
        return true;
    }
    int next_cap = state->history_cap == 0 ? 8 : state->history_cap * 2;
    HistoryEntry *next = (HistoryEntry *)realloc(state->history,
                                                 sizeof(HistoryEntry) * (size_t)next_cap);
    if (next == NULL) {
        return false;
    }
    state->history = next;
    state->history_cap = next_cap;
    return true;
}

void record_entry(Store *state, const char *kind, const char *ident,
                  const int *indices, const int *old_values, int count) {
    if (!grow_history(state)) {
        return;
    }
    HistoryEntry *entry = &state->history[state->history_count];
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    strncpy(entry->ident, ident, sizeof(entry->ident) - 1);
    entry->count = count;
    entry->indices = NULL;
    entry->old_values = NULL;
    if (count > 0) {
        entry->indices = (int *)malloc(sizeof(int) * (size_t)count);
        entry->old_values = (int *)malloc(sizeof(int) * (size_t)count);
        if (entry->indices == NULL || entry->old_values == NULL) {
            free(entry->indices);
            free(entry->old_values);
            entry->indices = NULL;
            entry->old_values = NULL;
            entry->count = 0;
            return;
        }
        for (int i = 0; i < count; i += 1) {
            entry->indices[i] = indices[i];
            entry->old_values[i] = old_values[i];
        }
    }
    state->history_count += 1;
    while (state->history_count > MAX_HISTORY) {
        free(state->history[0].indices);
        free(state->history[0].old_values);
        for (int i = 0; i + 1 < state->history_count; i += 1) {
            state->history[i] = state->history[i + 1];
        }
        state->history_count -= 1;
    }
}

int history_depth(Store *state) {
    return state->history_count;
}

bool apply_undo(Store *state, char *kind_out, char *ident_out, int *restored) {
    if (state->history_count == 0) {
        return false;
    }
    HistoryEntry entry = state->history[state->history_count - 1];
    state->history_count -= 1;
    strncpy(kind_out, entry.kind, 7);
    kind_out[7] = '\0';
    strncpy(ident_out, entry.ident, 16);
    ident_out[16] = '\0';
    *restored = 0;
    if (strcmp(entry.kind, "IMG") == 0) {
        drop_image(state, entry.ident);
        free(entry.indices);
        free(entry.old_values);
        return true;
    }
    Image *image = find_image(state, entry.ident);
    if (image != NULL) {
        for (int i = 0; i < entry.count; i += 1) {
            image->cells[entry.indices[i]] = entry.old_values[i];
            *restored += 1;
        }
    }
    free(entry.indices);
    free(entry.old_values);
    return true;
}
