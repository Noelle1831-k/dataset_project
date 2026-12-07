from parser import (parse_int, valid_token, valid_category, valid_field)
from store import Experience, Booking


def _err(code):
    return ["ERR " + code]


def add(store, hist, tokens):
    if len(tokens) != 9:
        return _err("ARGS")
    eid, name, cat, loc = tokens[1], tokens[2], tokens[3], tokens[4]
    dur = parse_int(tokens[5], 1, 100000)
    cost = parse_int(tokens[6], 0, 100000000)
    seats = parse_int(tokens[7], 0, 100000)
    rating = parse_int(tokens[8], 0, 10000)
    if not (valid_token(eid) and valid_token(name) and valid_token(loc)):
        return _err("ARGS")
    if not valid_category(cat):
        return _err("ARGS")
    if dur is None or cost is None or seats is None or rating is None:
        return _err("ARGS")
    if store.find(eid) is not None:
        return _err("EXISTS")
    exp = Experience(eid, name, cat, loc, dur, cost, seats, rating)
    if not store.put(exp):
        return _err("FULL")
    hist.push({"kind": "add", "eid": eid})
    return ["OK ADD " + eid]


def _new_value(field, raw, exp):
    if field == "name" or field == "locality":
        if not valid_token(raw):
            return None
        return raw
    if field == "category":
        if not valid_category(raw):
            return None
        return raw
    if field == "duration":
        return parse_int(raw, 1, 100000)
    if field == "cost":
        return parse_int(raw, 0, 100000000)
    if field == "seats":
        value = parse_int(raw, 0, 100000)
        if value is None or value < exp.booked:
            return None
        return value
    return parse_int(raw, 0, 10000)


def update(store, hist, tokens):
    if len(tokens) != 4:
        return _err("ARGS")
    exp = store.find(tokens[1])
    if exp is None:
        return _err("NOTFOUND")
    field = tokens[2]
    if not valid_field(field):
        return _err("ARGS")
    value = _new_value(field, tokens[3], exp)
    if value is None:
        return _err("ARGS")
    snap = exp.clone()
    if field == "name":
        exp.name = value
    elif field == "category":
        exp.cat = value
    elif field == "locality":
        exp.loc = value
    elif field == "duration":
        exp.dur = value
    elif field == "cost":
        exp.cost = value
    elif field == "seats":
        exp.seats = value
    else:
        exp.rating = value
    hist.push({"kind": "upd", "eid": exp.eid, "snap": snap})
    return ["OK UPD %s %s" % (exp.eid, field)]


def delete(store, hist, tokens):
    if len(tokens) != 2:
        return _err("ARGS")
    exp = store.find(tokens[1])
    if exp is None:
        return _err("NOTFOUND")
    if exp.booked > 0:
        return _err("STATE")
    snap = exp.clone()
    exp.active = False
    hist.push({"kind": "del", "eid": exp.eid, "snap": snap})
    return ["OK DEL " + exp.eid]


def book(store, hist, tokens):
    if len(tokens) != 3:
        return _err("ARGS")
    qty = parse_int(tokens[2], 1, 100000)
    if qty is None:
        return _err("ARGS")
    exp = store.find(tokens[1])
    if exp is None:
        return _err("NOTFOUND")
    if qty > exp.seats:
        return _err("FULL")
    if store.free_book_slot() < 0:
        return _err("FULL")
    bid = "B%d" % store.next_book
    store.next_book += 1
    cost = qty * exp.cost
    store.put_booking(Booking(bid, exp.eid, qty, cost))
    exp.seats -= qty
    exp.booked += qty
    hist.push({"kind": "book", "eid": exp.eid, "bid": bid})
    return ["OK BOOK %s %s %d %d" % (bid, exp.eid, qty, cost)]


def cancel(store, hist, tokens):
    if len(tokens) != 2:
        return _err("ARGS")
    booking = store.find_booking(tokens[1])
    if booking is None:
        return _err("NOTFOUND")
    exp = store.find(booking.eid)
    if exp is None:
        return _err("STATE")
    booking.active = False
    exp.seats += booking.qty
    exp.booked -= booking.qty
    hist.push({"kind": "cancel", "eid": exp.eid,
               "bid": booking.bid, "booking": booking.clone()})
    return ["OK CANCEL " + booking.bid]


def review(store, hist, tokens):
    if len(tokens) != 3:
        return _err("ARGS")
    rating = parse_int(tokens[2], 0, 10000)
    if rating is None:
        return _err("ARGS")
    exp = store.find(tokens[1])
    if exp is None:
        return _err("NOTFOUND")
    old_rating = exp.rating
    old_reviews = exp.reviews
    exp.rating = (exp.rating * exp.reviews + rating) // (exp.reviews + 1)
    exp.reviews += 1
    hist.push({"kind": "review", "eid": exp.eid,
               "old_rating": old_rating, "old_reviews": old_reviews})
    return ["OK REVIEW %s %d %d" % (exp.eid, exp.rating, exp.reviews)]


def pref(store, hist, tokens):
    if len(tokens) != 3:
        return _err("ARGS")
    if not valid_category(tokens[1]):
        return _err("ARGS")
    weight = parse_int(tokens[2], 0, 10000)
    if weight is None:
        return _err("ARGS")
    cat = tokens[1]
    old = store.prefs[cat]
    store.prefs[cat] = weight
    hist.push({"kind": "pref", "cat": cat, "old": old})
    return ["OK PREF %s %d" % (cat, weight)]
