#include "app.h"

static void restore_update(Store *st, const UndoRec *rec) {
    Source *source = store_find(st, rec->id);
    if (source == NULL) {
        return;
    }
    copy_text(source->category, sizeof(source->category), rec->category);
    source->target = rec->target;
}

static void restore_target(Store *st, const UndoRec *rec) {
    Source *source = store_find(st, rec->id);
    if (source == NULL) {
        return;
    }
    source->target = rec->target;
}

static void restore_book(Store *st, const UndoRec *rec) {
    Source *source = store_find(st, rec->id);
    if (source == NULL) {
        return;
    }
    source->total -= rec->amount;
    if (source->total < 0) {
        source->total = 0;
    }
    source->count -= rec->count;
    if (source->count < 0) {
        source->count = 0;
    }
}

static void restore_unbook(Store *st, const UndoRec *rec) {
    Source *source = store_find(st, rec->id);
    if (source == NULL) {
        return;
    }
    source->total += rec->amount;
    source->count += rec->count;
}

bool history_undo(Store *st, char *op_out, char *id_out) {
    UndoRec rec;
    if (!store_pop(st, &rec)) {
        return false;
    }
    if (strcmp(rec.kind, "create") == 0) {
        store_remove(st, rec.id);
    } else if (strcmp(rec.kind, "update") == 0) {
        restore_update(st, &rec);
    } else if (strcmp(rec.kind, "target") == 0) {
        restore_target(st, &rec);
    } else if (strcmp(rec.kind, "book") == 0) {
        restore_book(st, &rec);
    } else if (strcmp(rec.kind, "unbook") == 0) {
        restore_unbook(st, &rec);
    } else {
        return false;
    }
    copy_text(op_out, KIND_LEN, rec.op);
    copy_text(id_out, MAX_ID_LEN + 1, rec.id);
    return true;
}
