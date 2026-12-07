#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void copy_text(char *dst, size_t size, const char *src) {
    strncpy(dst, src, size - 1);
    dst[size - 1] = '\0';
}

void cmd_add(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 9) {
        fail("ARGS");
        return;
    }
    long long dur = 0;
    long long cost = 0;
    long long seats = 0;
    long long rating = 0;
    if (!parse_int(tokens->tok[5], 1, 100000, &dur) ||
        !parse_int(tokens->tok[6], 0, 100000000, &cost) ||
        !parse_int(tokens->tok[7], 0, 100000, &seats) ||
        !parse_int(tokens->tok[8], 0, 10000, &rating)) {
        fail("ARGS");
        return;
    }
    if (!valid_token(tokens->tok[1]) || !valid_token(tokens->tok[2]) ||
        !valid_token(tokens->tok[4]) || !valid_category(tokens->tok[3])) {
        fail("ARGS");
        return;
    }
    if (store_find(store, tokens->tok[1]) != NULL) {
        fail("EXISTS");
        return;
    }
    Experience exp;
    memset(&exp, 0, sizeof(exp));
    copy_text(exp.eid, sizeof(exp.eid), tokens->tok[1]);
    copy_text(exp.name, sizeof(exp.name), tokens->tok[2]);
    copy_text(exp.cat, sizeof(exp.cat), tokens->tok[3]);
    copy_text(exp.loc, sizeof(exp.loc), tokens->tok[4]);
    exp.dur = dur;
    exp.cost = cost;
    exp.seats = (int)seats;
    exp.rating = (int)rating;
    exp.active = 1;
    if (!store_put(store, &exp)) {
        fail("FULL");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_ADD;
    copy_text(rec.eid, sizeof(rec.eid), exp.eid);
    history_push(hist, &rec);
    printf("OK ADD %s\n", exp.eid);
}

static int numeric_value(const char *field, const char *raw,
                         const Experience *exp, long long *value) {
    if (strcmp(field, "duration") == 0) {
        return parse_int(raw, 1, 100000, value);
    }
    if (strcmp(field, "cost") == 0) {
        return parse_int(raw, 0, 100000000, value);
    }
    if (strcmp(field, "seats") == 0) {
        if (!parse_int(raw, 0, 100000, value)) {
            return 0;
        }
        return *value >= exp->booked;
    }
    return parse_int(raw, 0, 10000, value);
}

void cmd_update(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 4) {
        fail("ARGS");
        return;
    }
    Experience *exp = store_find(store, tokens->tok[1]);
    if (exp == NULL) {
        fail("NOTFOUND");
        return;
    }
    const char *field = tokens->tok[2];
    const char *raw = tokens->tok[3];
    if (!valid_field(field)) {
        fail("ARGS");
        return;
    }
    long long value = 0;
    if (strcmp(field, "name") == 0 || strcmp(field, "locality") == 0) {
        if (!valid_token(raw)) {
            fail("ARGS");
            return;
        }
    } else if (strcmp(field, "category") == 0) {
        if (!valid_category(raw)) {
            fail("ARGS");
            return;
        }
    } else if (!numeric_value(field, raw, exp, &value)) {
        fail("ARGS");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_UPD;
    copy_text(rec.eid, sizeof(rec.eid), exp->eid);
    rec.snap = *exp;
    if (strcmp(field, "name") == 0) {
        copy_text(exp->name, sizeof(exp->name), raw);
    } else if (strcmp(field, "category") == 0) {
        copy_text(exp->cat, sizeof(exp->cat), raw);
    } else if (strcmp(field, "locality") == 0) {
        copy_text(exp->loc, sizeof(exp->loc), raw);
    } else if (strcmp(field, "duration") == 0) {
        exp->dur = value;
    } else if (strcmp(field, "cost") == 0) {
        exp->cost = value;
    } else if (strcmp(field, "seats") == 0) {
        exp->seats = (int)value;
    } else {
        exp->rating = (int)value;
    }
    history_push(hist, &rec);
    printf("OK UPD %s %s\n", exp->eid, field);
}

void cmd_delete(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 2) {
        fail("ARGS");
        return;
    }
    Experience *exp = store_find(store, tokens->tok[1]);
    if (exp == NULL) {
        fail("NOTFOUND");
        return;
    }
    if (exp->booked > 0) {
        fail("STATE");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_DEL;
    copy_text(rec.eid, sizeof(rec.eid), exp->eid);
    rec.snap = *exp;
    exp->active = 0;
    history_push(hist, &rec);
    printf("OK DEL %s\n", rec.eid);
}

void cmd_book(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 3) {
        fail("ARGS");
        return;
    }
    long long qty = 0;
    if (!parse_int(tokens->tok[2], 1, 100000, &qty)) {
        fail("ARGS");
        return;
    }
    Experience *exp = store_find(store, tokens->tok[1]);
    if (exp == NULL) {
        fail("NOTFOUND");
        return;
    }
    if (qty > exp->seats) {
        fail("FULL");
        return;
    }
    if (store->book_count >= MAX_BOOK) {
        fail("FULL");
        return;
    }
    char bid[32];
    snprintf(bid, sizeof(bid), "B%d", store->next_book);
    store->next_book += 1;
    long long total = qty * exp->cost;
    Booking booking;
    memset(&booking, 0, sizeof(booking));
    copy_text(booking.bid, sizeof(booking.bid), bid);
    copy_text(booking.eid, sizeof(booking.eid), exp->eid);
    booking.qty = (int)qty;
    booking.cost = total;
    booking.active = 1;
    store_add_booking(store, &booking);
    exp->seats -= (int)qty;
    exp->booked += (int)qty;
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_BOOK;
    copy_text(rec.eid, sizeof(rec.eid), exp->eid);
    copy_text(rec.bid, sizeof(rec.bid), bid);
    history_push(hist, &rec);
    printf("OK BOOK %s %s %lld %lld\n", bid, exp->eid, qty, total);
}

void cmd_cancel(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 2) {
        fail("ARGS");
        return;
    }
    Booking *booking = store_find_booking(store, tokens->tok[1]);
    if (booking == NULL) {
        fail("NOTFOUND");
        return;
    }
    Experience *exp = store_find(store, booking->eid);
    if (exp == NULL) {
        fail("STATE");
        return;
    }
    booking->active = 0;
    exp->seats += booking->qty;
    exp->booked -= booking->qty;
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_CANCEL;
    copy_text(rec.eid, sizeof(rec.eid), exp->eid);
    copy_text(rec.bid, sizeof(rec.bid), booking->bid);
    rec.bsnap = *booking;
    history_push(hist, &rec);
    printf("OK CANCEL %s\n", booking->bid);
}

void cmd_review(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 3) {
        fail("ARGS");
        return;
    }
    long long rating = 0;
    if (!parse_int(tokens->tok[2], 0, 10000, &rating)) {
        fail("ARGS");
        return;
    }
    Experience *exp = store_find(store, tokens->tok[1]);
    if (exp == NULL) {
        fail("NOTFOUND");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_REVIEW;
    copy_text(rec.eid, sizeof(rec.eid), exp->eid);
    rec.old_rating = exp->rating;
    rec.old_reviews = exp->reviews;
    exp->rating = (int)(((long long)exp->rating * exp->reviews + rating) /
                        (exp->reviews + 1));
    exp->reviews += 1;
    history_push(hist, &rec);
    printf("OK REVIEW %s %d %d\n", exp->eid, exp->rating, exp->reviews);
}

void cmd_pref(Store *store, History *hist, const Tokens *tokens) {
    if (tokens->count != 3) {
        fail("ARGS");
        return;
    }
    int idx = category_index(tokens->tok[1]);
    if (idx < 0) {
        fail("ARGS");
        return;
    }
    long long weight = 0;
    if (!parse_int(tokens->tok[2], 0, 10000, &weight)) {
        fail("ARGS");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = UNDO_PREF;
    copy_text(rec.cat, sizeof(rec.cat), tokens->tok[1]);
    rec.old_weight = store->prefs[idx];
    store->prefs[idx] = (int)weight;
    history_push(hist, &rec);
    printf("OK PREF %s %lld\n", tokens->tok[1], weight);
}
