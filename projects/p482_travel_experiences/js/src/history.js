function bookingAny(store, bid) {
  for (const book of store.books) {
    if (book.bid === bid) {
      return book;
    }
  }
  return null;
}

function restoreExp(store, snap) {
  const cur = store.find(snap.eid);
  if (cur !== null) {
    const idx = store.exps.indexOf(cur);
    store.exps[idx] = snap.clone();
  } else {
    store.put(snap.clone());
  }
}

class History {
  constructor() {
    this.items = [];
  }

  push(rec) {
    this.items.push(rec);
    if (this.items.length > 128) {
      this.items.shift();
    }
  }

  pop() {
    if (this.items.length === 0) {
      return null;
    }
    return this.items.pop();
  }
}

function undo(store, hist) {
  const rec = hist.pop();
  if (rec === null) {
    return ["ERR EMPTY"];
  }
  const kind = rec.kind;
  if (kind === "add") {
    const exp = store.find(rec.eid);
    if (exp !== null) {
      exp.active = false;
    }
  } else if (kind === "upd" || kind === "del") {
    restoreExp(store, rec.snap);
  } else if (kind === "book") {
    const booking = bookingAny(store, rec.bid);
    const exp = store.find(rec.eid);
    if (booking !== null && booking.active) {
      booking.active = false;
      if (exp !== null) {
        exp.seats += booking.qty;
        exp.booked -= booking.qty;
      }
    }
  } else if (kind === "cancel") {
    const snap = rec.booking;
    const booking = bookingAny(store, rec.bid);
    const exp = store.find(rec.eid);
    if (booking !== null && !booking.active) {
      booking.active = true;
      if (exp !== null) {
        exp.seats -= snap.qty;
        exp.booked += snap.qty;
      }
    }
  } else if (kind === "review") {
    const exp = store.find(rec.eid);
    if (exp !== null) {
      exp.rating = rec.oldRating;
      exp.reviews = rec.oldReviews;
    }
  } else if (kind === "pref") {
    store.prefs[rec.cat] = rec.old;
  }
  return ["OK UNDO " + kind];
}

module.exports = { History, undo };
