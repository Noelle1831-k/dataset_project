#include "app.hpp"

static std::vector<std::string> fail(const std::string &code) {
    return std::vector<std::string>{"ERR " + code};
}

std::vector<std::string> cmd_add(Store &store, History &hist,
                                 const std::vector<std::string> &tokens) {
    if (tokens.size() != 9) {
        return fail("ARGS");
    }
    long long dur = 0;
    long long cost = 0;
    long long seats = 0;
    long long rating = 0;
    if (!parse_int(tokens[5], 1, 100000, dur) ||
        !parse_int(tokens[6], 0, 100000000, cost) ||
        !parse_int(tokens[7], 0, 100000, seats) ||
        !parse_int(tokens[8], 0, 10000, rating)) {
        return fail("ARGS");
    }
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) ||
        !valid_token(tokens[4]) || !valid_category(tokens[3])) {
        return fail("ARGS");
    }
    if (store.find(tokens[1]) != NULL) {
        return fail("EXISTS");
    }
    Experience exp(tokens[1], tokens[2], tokens[3], tokens[4],
                   dur, cost, static_cast<int>(seats), static_cast<int>(rating));
    if (!store.put(exp)) {
        return fail("FULL");
    }
    UndoRec rec;
    rec.kind = "add";
    rec.eid = tokens[1];
    hist.push(rec);
    return std::vector<std::string>{"OK ADD " + tokens[1]};
}

static bool numeric_value(const std::string &field, const std::string &raw,
                          Experience *exp, long long &value) {
    if (field == "duration") {
        return parse_int(raw, 1, 100000, value);
    }
    if (field == "cost") {
        return parse_int(raw, 0, 100000000, value);
    }
    if (field == "seats") {
        if (!parse_int(raw, 0, 100000, value)) {
            return false;
        }
        return value >= exp->booked;
    }
    return parse_int(raw, 0, 10000, value);
}

std::vector<std::string> cmd_update(Store &store, History &hist,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return fail("ARGS");
    }
    Experience *exp = store.find(tokens[1]);
    if (exp == NULL) {
        return fail("NOTFOUND");
    }
    const std::string &field = tokens[2];
    if (!valid_field(field)) {
        return fail("ARGS");
    }
    long long value = 0;
    if (field == "name" || field == "locality") {
        if (!valid_token(tokens[3])) {
            return fail("ARGS");
        }
    } else if (field == "category") {
        if (!valid_category(tokens[3])) {
            return fail("ARGS");
        }
    } else if (!numeric_value(field, tokens[3], exp, value)) {
        return fail("ARGS");
    }
    UndoRec rec;
    rec.kind = "upd";
    rec.eid = exp->eid;
    rec.snap = exp->clone();
    if (field == "name") {
        exp->name = tokens[3];
    } else if (field == "category") {
        exp->cat = tokens[3];
    } else if (field == "locality") {
        exp->loc = tokens[3];
    } else if (field == "duration") {
        exp->dur = value;
    } else if (field == "cost") {
        exp->cost = value;
    } else if (field == "seats") {
        exp->seats = static_cast<int>(value);
    } else {
        exp->rating = static_cast<int>(value);
    }
    hist.push(rec);
    return std::vector<std::string>{"OK UPD " + exp->eid + " " + field};
}

std::vector<std::string> cmd_delete(Store &store, History &hist,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return fail("ARGS");
    }
    Experience *exp = store.find(tokens[1]);
    if (exp == NULL) {
        return fail("NOTFOUND");
    }
    if (exp->booked > 0) {
        return fail("STATE");
    }
    UndoRec rec;
    rec.kind = "del";
    rec.eid = exp->eid;
    rec.snap = exp->clone();
    exp->active = false;
    hist.push(rec);
    return std::vector<std::string>{"OK DEL " + exp->eid};
}

std::vector<std::string> cmd_book(Store &store, History &hist,
                                  const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    long long qty = 0;
    if (!parse_int(tokens[2], 1, 100000, qty)) {
        return fail("ARGS");
    }
    Experience *exp = store.find(tokens[1]);
    if (exp == NULL) {
        return fail("NOTFOUND");
    }
    if (qty > exp->seats) {
        return fail("FULL");
    }
    if (store.books.size() >= 1024) {
        return fail("FULL");
    }
    std::string bid = "B" + std::to_string(store.next_book);
    store.next_book += 1;
    long long total = qty * exp->cost;
    store.books.push_back(Booking(bid, exp->eid, static_cast<int>(qty), total));
    exp->seats -= static_cast<int>(qty);
    exp->booked += static_cast<int>(qty);
    UndoRec rec;
    rec.kind = "book";
    rec.eid = exp->eid;
    rec.bid = bid;
    hist.push(rec);
    return std::vector<std::string>{"OK BOOK " + bid + " " + exp->eid + " " +
                                    std::to_string(qty) + " " + std::to_string(total)};
}

std::vector<std::string> cmd_cancel(Store &store, History &hist,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return fail("ARGS");
    }
    Booking *booking = store.find_booking(tokens[1]);
    if (booking == NULL) {
        return fail("NOTFOUND");
    }
    Experience *exp = store.find(booking->eid);
    if (exp == NULL) {
        return fail("STATE");
    }
    booking->active = false;
    exp->seats += booking->qty;
    exp->booked -= booking->qty;
    UndoRec rec;
    rec.kind = "cancel";
    rec.eid = exp->eid;
    rec.bid = booking->bid;
    rec.bsnap = booking->clone();
    hist.push(rec);
    return std::vector<std::string>{"OK CANCEL " + booking->bid};
}

std::vector<std::string> cmd_review(Store &store, History &hist,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    long long rating = 0;
    if (!parse_int(tokens[2], 0, 10000, rating)) {
        return fail("ARGS");
    }
    Experience *exp = store.find(tokens[1]);
    if (exp == NULL) {
        return fail("NOTFOUND");
    }
    UndoRec rec;
    rec.kind = "review";
    rec.eid = exp->eid;
    rec.old_rating = exp->rating;
    rec.old_reviews = exp->reviews;
    exp->rating = static_cast<int>(
        (static_cast<long long>(exp->rating) * exp->reviews + rating) /
        (exp->reviews + 1));
    exp->reviews += 1;
    hist.push(rec);
    return std::vector<std::string>{"OK REVIEW " + exp->eid + " " +
                                    std::to_string(exp->rating) + " " +
                                    std::to_string(exp->reviews)};
}

std::vector<std::string> cmd_pref(Store &store, History &hist,
                                  const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return fail("ARGS");
    }
    int idx = category_index(tokens[1]);
    if (idx < 0) {
        return fail("ARGS");
    }
    long long weight = 0;
    if (!parse_int(tokens[2], 0, 10000, weight)) {
        return fail("ARGS");
    }
    UndoRec rec;
    rec.kind = "pref";
    rec.cat = tokens[1];
    rec.old_weight = store.prefs[idx];
    store.prefs[idx] = static_cast<int>(weight);
    hist.push(rec);
    return std::vector<std::string>{"OK PREF " + tokens[1] + " " +
                                    std::to_string(weight)};
}
