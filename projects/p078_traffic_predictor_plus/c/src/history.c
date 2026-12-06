#include "app.h"

void undo_init(UndoStack *u) {
    u->count = 0;
    u->limit = MAX_FRAMES;
    int i = 0;
    while (i < MAX_FRAMES) {
        u->frames[i] = NULL;
        i += 1;
    }
}

bool undo_push(UndoStack *u, const Store *s) {
    if (u->count >= u->limit) {
        free(u->frames[0]);
        int i = 1;
        while (i < u->count) {
            u->frames[i - 1] = u->frames[i];
            i += 1;
        }
        u->count -= 1;
        u->frames[u->count] = NULL;
    }
    Store *frame = (Store *)malloc(sizeof(Store));
    if (frame == NULL) {
        return false;
    }
    *frame = *s;
    u->frames[u->count] = frame;
    u->count += 1;
    return true;
}

bool undo_pop(UndoStack *u, Store *out) {
    if (u->count <= 0) {
        return false;
    }
    u->count -= 1;
    *out = *u->frames[u->count];
    free(u->frames[u->count]);
    u->frames[u->count] = NULL;
    return true;
}

void undo_free(UndoStack *u) {
    while (u->count > 0) {
        u->count -= 1;
        free(u->frames[u->count]);
        u->frames[u->count] = NULL;
    }
}
