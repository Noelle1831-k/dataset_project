#include "app.h"

void history_init(History *h) {
    h->slots = (Snapshot *)malloc(sizeof(Snapshot) * (size_t)HISTORY_CAP);
    h->depth = 0;
    if (h->slots == NULL) {
        h->cap = 0;
    } else {
        h->cap = HISTORY_CAP;
    }
}

void history_free(History *h) {
    if (h->slots != NULL) {
        free(h->slots);
    }
    h->slots = NULL;
    h->depth = 0;
    h->cap = 0;
}

void history_push(History *h, const World *w) {
    if (h->cap <= 0) {
        return;
    }
    if (h->depth >= h->cap) {
        memmove(&h->slots[0], &h->slots[1], sizeof(Snapshot) * (size_t)(h->cap - 1));
        h->depth = h->cap - 1;
    }
    take_snapshot(w, &h->slots[h->depth]);
    h->depth += 1;
}

void history_pop(History *h) {
    if (h->depth > 0) {
        h->depth -= 1;
    }
}

void history_clear(History *h) {
    h->depth = 0;
}

char *history_undo(World *w, History *h) {
    if (h->depth == 0) {
        return err_msg("UNDO_EMPTY");
    }
    h->depth -= 1;
    restore_snapshot(w, &h->slots[h->depth]);
    return make_msg("OK UNDO restored=%d", h->depth);
}
