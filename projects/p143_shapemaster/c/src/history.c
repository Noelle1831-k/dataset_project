#include "app.h"

void history_push(State *st) {
    if (st->depth >= HISTORY_CAP) {
        free(st->frames[0].items);
        int idx = 1;
        while (idx < st->depth) {
            st->frames[idx - 1] = st->frames[idx];
            idx += 1;
        }
        st->depth -= 1;
        st->frames[st->depth].items = NULL;
        st->frames[st->depth].count = 0;
    }
    Frame *frame = &st->frames[st->depth];
    frame->count = st->table.count;
    frame->items = NULL;
    if (frame->count > 0) {
        size_t bytes = sizeof(Shape) * (size_t)frame->count;
        frame->items = (Shape *)malloc(bytes);
        if (frame->items != NULL) {
            memcpy(frame->items, st->table.items, bytes);
        } else {
            frame->count = 0;
        }
    }
    st->depth += 1;
}

long long history_undo(State *st) {
    if (st->depth == 0) {
        return -1;
    }
    st->depth -= 1;
    Frame *frame = &st->frames[st->depth];
    table_clear(&st->table);
    if (frame->count > 0) {
        table_assign(&st->table, frame->items, frame->count);
    }
    free(frame->items);
    frame->items = NULL;
    frame->count = 0;
    return (long long)st->depth;
}
