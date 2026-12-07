#include "app.h"

static void drop_oldest(Store *state) {
    for (int index = 0; index < state->hcount - 1; index += 1) {
        state->history[index] = state->history[index + 1];
    }
    state->hcount -= 1;
}

void record_add(Store *state, const char *body_id) {
    if (state->hcount >= MAX_HISTORY) {
        drop_oldest(state);
    }
    HistEntry *entry = &state->history[state->hcount];
    entry->kind = 1;
    memset(&entry->body, 0, sizeof(entry->body));
    strncpy(entry->body.id, body_id, sizeof(entry->body.id) - 1);
    entry->body.id[sizeof(entry->body.id) - 1] = '\0';
    state->hcount += 1;
}

void record_update(Store *state, const Body *body) {
    if (state->hcount >= MAX_HISTORY) {
        drop_oldest(state);
    }
    HistEntry *entry = &state->history[state->hcount];
    entry->kind = 2;
    copy_body(&entry->body, body);
    state->hcount += 1;
}

void record_delete(Store *state, const Body *body) {
    if (state->hcount >= MAX_HISTORY) {
        drop_oldest(state);
    }
    HistEntry *entry = &state->history[state->hcount];
    entry->kind = 3;
    copy_body(&entry->body, body);
    state->hcount += 1;
}

int history_depth(const Store *state) {
    return state->hcount;
}

const char *undo_command(Store *state) {
    if (state->hcount == 0) {
        return NULL;
    }
    state->hcount -= 1;
    HistEntry *entry = &state->history[state->hcount];
    if (entry->kind == 1) {
        remove_body(state, entry->body.id);
        return "add";
    }
    upsert_body(state, &entry->body);
    if (entry->kind == 2) {
        return "update";
    }
    return "delete";
}
