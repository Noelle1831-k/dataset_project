#include "app.h"

static void restore_exp(Store *store, const Experience *snap) {
    Experience *cur = store_find(store, snap->eid);
    if (cur != NULL) {
        *cur = *snap;
    } else {
        store_put(store, snap);
    }
}

static const char *kind_name(int kind) {
    if (kind == UNDO_ADD) {
        return "add";
    }
    if (kind == UNDO_UPD) {
        return "upd";
    }
    if (kind == UNDO_DEL) {
        return "del";
    }
    if (kind == UNDO_BOOK) {
        return "book";
    }
    if (kind == UNDO_CANCEL) {
        return "cancel";
    }
    if (kind == UNDO_REVIEW) {
        return "review";
    }
    return "pref";
}

void cmd_undo(Store *store, History *hist) {
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    if (!history_pop(hist, &rec)) {
        printf("ERR EMPTY\n");
        return;
    }
    if (rec.kind == UNDO_ADD) {
        Experience *exp = store_find(store, rec.eid);
        if (exp != NULL) {
            exp->active = 0;
        }
    } else if (rec.kind == UNDO_UPD || rec.kind == UNDO_DEL) {
        restore_exp(store, &rec.snap);
    } else if (rec.kind == UNDO_BOOK) {
        Booking *booking = store_find_booking_any(store, rec.bid);
        Experience *exp = store_find(store, rec.eid);
        if (booking != NULL && booking->active) {
            booking->active = 0;
            if (exp != NULL) {
                exp->seats += booking->qty;
                exp->booked -= booking->qty;
            }
        }
    } else if (rec.kind == UNDO_CANCEL) {
        Booking *booking = store_find_booking_any(store, rec.bid);
        Experience *exp = store_find(store, rec.eid);
        if (booking != NULL && !booking->active) {
            booking->active = 1;
            if (exp != NULL) {
                exp->seats -= rec.bsnap.qty;
                exp->booked += rec.bsnap.qty;
            }
        }
    } else if (rec.kind == UNDO_REVIEW) {
        Experience *exp = store_find(store, rec.eid);
        if (exp != NULL) {
            exp->rating = rec.old_rating;
            exp->reviews = rec.old_reviews;
        }
    } else if (rec.kind == UNDO_PREF) {
        int idx = category_index(rec.cat);
        if (idx >= 0) {
            store->prefs[idx] = rec.old_weight;
        }
    }
    printf("OK UNDO %s\n", kind_name(rec.kind));
}
