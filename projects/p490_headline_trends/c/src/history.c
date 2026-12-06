#include "app.h"

void history_init(History *h) {
    h->frames = (Frame *) malloc((size_t) HISTORY_LIMIT * sizeof(Frame));
    h->count = 0;
}

void history_free(History *h) {
    free(h->frames);
    h->frames = NULL;
    h->count = 0;
}

void record_frame(History *h, int op, const Item *item) {
    if (h->frames == NULL) {
        return;
    }
    if (h->count >= HISTORY_LIMIT) {
        memmove(h->frames, h->frames + 1,
                (size_t) (HISTORY_LIMIT - 1) * sizeof(Frame));
        h->count = HISTORY_LIMIT - 1;
    }
    h->frames[h->count].op = op;
    h->frames[h->count].snapshot = *item;
    h->count += 1;
}

int undo_last(Globals *g, History *h, Frame *out) {
    if (h->count <= 0) {
        return 0;
    }
    h->count -= 1;
    *out = h->frames[h->count];
    if (out->op == OP_ADD) {
        remove_item(g, out->snapshot.ident);
    } else {
        insert_item(g, &out->snapshot);
    }
    return 1;
}
