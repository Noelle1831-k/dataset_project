#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, int kind, const char *id, const Layer *prev) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    Undo *undo = &journal->items[journal->count];
    memset(undo, 0, sizeof(*undo));
    undo->kind = kind;
    strncpy(undo->id, id, ID_MAX);
    undo->id[ID_MAX] = '\0';
    if (prev != NULL) {
        undo->a = prev->strokes;
        undo->b = prev->intensity;
        undo->c = prev->palette;
        undo->d = prev->filter_count;
        undo->e = prev->filter_total;
    }
    journal->count += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Registry *registry, Journal *journal, int64_t steps, int64_t *undone) {
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_RANGE;
    }
    *undone = 0;
    while (*undone < steps) {
        Undo undo = journal->items[journal->count - 1];
        journal->count -= 1;
        if (undo.kind == UNDO_CREATE) {
            reg_drop(registry, undo.id);
        } else {
            Layer *layer = reg_find(registry, undo.id);
            if (layer != NULL && undo.kind == UNDO_REMOVE) {
                layer->live = true;
            } else if (layer != NULL) {
                layer->strokes = undo.a;
                layer->intensity = undo.b;
                layer->palette = undo.c;
                layer->filter_count = undo.d;
                layer->filter_total = undo.e;
            }
        }
        *undone += 1;
    }
    return ST_OK;
}
