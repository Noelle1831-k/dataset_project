#include "app.h"

static int push_entry(State *state, const char *kind, const char *image_id,
                      int *grid, int count) {
    if (state->history_count >= state->history_cap) {
        int next_cap = state->history_cap == 0 ? 16 : state->history_cap * 2;
        HistoryEntry *grown = (HistoryEntry *)realloc(
            state->history, sizeof(HistoryEntry) * (size_t)next_cap);
        if (grown == NULL) {
            return 0;
        }
        state->history = grown;
        state->history_cap = next_cap;
    }
    HistoryEntry *entry = &state->history[state->history_count];
    memset(entry, 0, sizeof(HistoryEntry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", image_id);
    entry->grid = grid;
    entry->count = count;
    state->history_count += 1;
    return 1;
}

int record_image(State *state, const char *image_id) {
    return push_entry(state, "IMAGE", image_id, NULL, 0);
}

int record_filter(State *state, const char *filter_id) {
    return push_entry(state, "FILTER", filter_id, NULL, 0);
}

int record_apply(State *state, const char *image_id, int *old_grid, int count) {
    return push_entry(state, "APPLY", image_id, old_grid, count);
}

int undo_last(State *state, HistoryEntry *out) {
    if (state->history_count <= 0) {
        return 0;
    }
    state->history_count -= 1;
    HistoryEntry *entry = &state->history[state->history_count];
    memset(out, 0, sizeof(HistoryEntry));
    snprintf(out->kind, sizeof(out->kind), "%s", entry->kind);
    snprintf(out->id, sizeof(out->id), "%s", entry->id);
    out->grid = entry->grid;
    out->count = entry->count;
    entry->grid = NULL;
    if (strcmp(out->kind, "IMAGE") == 0) {
        remove_image(state, out->id);
    } else if (strcmp(out->kind, "FILTER") == 0) {
        remove_filter(state, out->id);
    } else {
        Image *image = find_image(state, out->id);
        if (image != NULL && out->grid != NULL) {
            free(image->grid);
            image->grid = out->grid;
            out->grid = NULL;
        }
    }
    state->undos += 1;
    return 1;
}
