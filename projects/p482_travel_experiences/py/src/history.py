from store import Booking


def _booking_any(store, bid):
    for book in store.books:
        if book.bid == bid:
            return book
    return None


def _restore_exp(store, snap):
    cur = store.find(snap.eid)
    if cur is not None:
        idx = store.exps.index(cur)
        store.exps[idx] = snap.clone()
    else:
        store.put(snap.clone())


class History:
    def __init__(self):
        self.items = []

    def push(self, rec):
        self.items.append(rec)
        if len(self.items) > 128:
            self.items.pop(0)

    def pop(self):
        if not self.items:
            return None
        return self.items.pop()


def undo(store, hist):
    rec = hist.pop()
    if rec is None:
        return ["ERR EMPTY"]
    kind = rec["kind"]
    if kind == "add":
        exp = store.find(rec["eid"])
        if exp is not None:
            exp.active = False
    elif kind == "upd" or kind == "del":
        _restore_exp(store, rec["snap"])
    elif kind == "book":
        booking = _booking_any(store, rec["bid"])
        exp = store.find(rec["eid"])
        if booking is not None and booking.active:
            booking.active = False
            if exp is not None:
                exp.seats += booking.qty
                exp.booked -= booking.qty
    elif kind == "cancel":
        snap = rec["booking"]
        booking = _booking_any(store, rec["bid"])
        exp = store.find(rec["eid"])
        if booking is not None and not booking.active:
            booking.active = True
            if exp is not None:
                exp.seats -= snap.qty
                exp.booked += snap.qty
    elif kind == "review":
        exp = store.find(rec["eid"])
        if exp is not None:
            exp.rating = rec["old_rating"]
            exp.reviews = rec["old_reviews"]
    elif kind == "pref":
        store.prefs[rec["cat"]] = rec["old"]
    return ["OK UNDO " + kind]
