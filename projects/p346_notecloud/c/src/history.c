#include "app.h"

void history_init(History *hist) {
    hist->depth = 0;
}

bool history_is_full(History *hist) {
    return hist->depth >= MAX_HISTORY;
}

int history_depth(History *hist) {
    return hist->depth;
}

bool history_push(History *hist, int kind, const Note *snap) {
    if (history_is_full(hist)) {
        return false;
    }
    HistoryRecord *record = &hist->records[hist->depth];
    record->kind = kind;
    record->snap = *snap;
    hist->depth += 1;
    return true;
}

bool history_undo(History *hist, Store *st, int count) {
    if (count <= 0 || count > hist->depth) {
        return false;
    }
    for (int step = 0; step < count; step++) {
        hist->depth -= 1;
        HistoryRecord *record = &hist->records[hist->depth];
        if (record->kind == KIND_CREATE) {
            store_remove_note(st, record->snap.id);
        } else if (record->kind == KIND_EDIT) {
            Note *current = store_get_note(st, record->snap.id);
            if (current != NULL) {
                store_restore_fields(current, &record->snap);
            }
        } else {
            store_restore_note(st, &record->snap);
        }
        st->rev += 1;
    }
    return true;
}
