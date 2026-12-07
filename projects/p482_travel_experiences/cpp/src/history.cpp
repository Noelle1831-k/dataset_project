#include "app.hpp"

static Booking *booking_any(Store &store, const std::string &bid) {
    for (std::size_t i = 0; i < store.books.size(); i += 1) {
        if (store.books[i].bid == bid) {
            return &store.books[i];
        }
    }
    return NULL;
}

static void restore_exp(Store &store, const Experience &snap) {
    Experience *cur = store.find(snap.eid);
    if (cur != NULL) {
        *cur = snap.clone();
    } else {
        store.put(snap.clone());
    }
}

std::vector<std::string> cmd_undo(Store &store, History &hist) {
    UndoRec rec;
    if (!hist.pop(rec)) {
        return std::vector<std::string>{"ERR EMPTY"};
    }
    if (rec.kind == "add") {
        Experience *exp = store.find(rec.eid);
        if (exp != NULL) {
            exp->active = false;
        }
    } else if (rec.kind == "upd" || rec.kind == "del") {
        restore_exp(store, rec.snap);
    } else if (rec.kind == "book") {
        Booking *booking = booking_any(store, rec.bid);
        Experience *exp = store.find(rec.eid);
        if (booking != NULL && booking->active) {
            booking->active = false;
            if (exp != NULL) {
                exp->seats += booking->qty;
                exp->booked -= booking->qty;
            }
        }
    } else if (rec.kind == "cancel") {
        Booking *booking = booking_any(store, rec.bid);
        Experience *exp = store.find(rec.eid);
        if (booking != NULL && !booking->active) {
            booking->active = true;
            if (exp != NULL) {
                exp->seats -= rec.bsnap.qty;
                exp->booked += rec.bsnap.qty;
            }
        }
    } else if (rec.kind == "review") {
        Experience *exp = store.find(rec.eid);
        if (exp != NULL) {
            exp->rating = rec.old_rating;
            exp->reviews = rec.old_reviews;
        }
    } else if (rec.kind == "pref") {
        int idx = category_index(rec.cat);
        if (idx >= 0) {
            store.prefs[idx] = rec.old_weight;
        }
    }
    return std::vector<std::string>{"OK UNDO " + rec.kind};
}
