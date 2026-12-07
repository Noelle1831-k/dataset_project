const { Experience, Booking } = require("./store");
const { parseInteger, validToken, validCategory, validField } = require("./parser");

function fail(code) {
  return ["ERR " + code];
}

function add(store, hist, tokens) {
  if (tokens.length !== 9) {
    return fail("ARGS");
  }
  const eid = tokens[1];
  const name = tokens[2];
  const cat = tokens[3];
  const loc = tokens[4];
  const dur = parseInteger(tokens[5], 1, 100000);
  const cost = parseInteger(tokens[6], 0, 100000000);
  const seats = parseInteger(tokens[7], 0, 100000);
  const rating = parseInteger(tokens[8], 0, 10000);
  if (!validToken(eid) || !validToken(name) || !validToken(loc)) {
    return fail("ARGS");
  }
  if (!validCategory(cat)) {
    return fail("ARGS");
  }
  if (dur === null || cost === null || seats === null || rating === null) {
    return fail("ARGS");
  }
  if (store.find(eid) !== null) {
    return fail("EXISTS");
  }
  const exp = new Experience(eid, name, cat, loc, dur, cost, seats, rating);
  if (!store.put(exp)) {
    return fail("FULL");
  }
  hist.push({ kind: "add", eid });
  return ["OK ADD " + eid];
}

function newValue(field, raw, exp) {
  if (field === "name" || field === "locality") {
    return validToken(raw) ? raw : null;
  }
  if (field === "category") {
    return validCategory(raw) ? raw : null;
  }
  if (field === "duration") {
    return parseInteger(raw, 1, 100000);
  }
  if (field === "cost") {
    return parseInteger(raw, 0, 100000000);
  }
  if (field === "seats") {
    const value = parseInteger(raw, 0, 100000);
    if (value === null || value < exp.booked) {
      return null;
    }
    return value;
  }
  return parseInteger(raw, 0, 10000);
}

function update(store, hist, tokens) {
  if (tokens.length !== 4) {
    return fail("ARGS");
  }
  const exp = store.find(tokens[1]);
  if (exp === null) {
    return fail("NOTFOUND");
  }
  const field = tokens[2];
  if (!validField(field)) {
    return fail("ARGS");
  }
  const value = newValue(field, tokens[3], exp);
  if (value === null) {
    return fail("ARGS");
  }
  const snap = exp.clone();
  if (field === "name") {
    exp.name = value;
  } else if (field === "category") {
    exp.cat = value;
  } else if (field === "locality") {
    exp.loc = value;
  } else if (field === "duration") {
    exp.dur = value;
  } else if (field === "cost") {
    exp.cost = value;
  } else if (field === "seats") {
    exp.seats = value;
  } else {
    exp.rating = value;
  }
  hist.push({ kind: "upd", eid: exp.eid, snap });
  return ["OK UPD " + exp.eid + " " + field];
}

function del(store, hist, tokens) {
  if (tokens.length !== 2) {
    return fail("ARGS");
  }
  const exp = store.find(tokens[1]);
  if (exp === null) {
    return fail("NOTFOUND");
  }
  if (exp.booked > 0) {
    return fail("STATE");
  }
  const snap = exp.clone();
  exp.active = false;
  hist.push({ kind: "del", eid: exp.eid, snap });
  return ["OK DEL " + exp.eid];
}

function book(store, hist, tokens) {
  if (tokens.length !== 3) {
    return fail("ARGS");
  }
  const qty = parseInteger(tokens[2], 1, 100000);
  if (qty === null) {
    return fail("ARGS");
  }
  const exp = store.find(tokens[1]);
  if (exp === null) {
    return fail("NOTFOUND");
  }
  if (qty > exp.seats) {
    return fail("FULL");
  }
  if (store.books.length >= 1024) {
    return fail("FULL");
  }
  const bid = "B" + store.nextBook;
  store.nextBook += 1;
  const cost = qty * exp.cost;
  store.putBooking(new Booking(bid, exp.eid, qty, cost));
  exp.seats -= qty;
  exp.booked += qty;
  hist.push({ kind: "book", eid: exp.eid, bid });
  return ["OK BOOK " + bid + " " + exp.eid + " " + qty + " " + cost];
}

function cancel(store, hist, tokens) {
  if (tokens.length !== 2) {
    return fail("ARGS");
  }
  const booking = store.findBooking(tokens[1]);
  if (booking === null) {
    return fail("NOTFOUND");
  }
  const exp = store.find(booking.eid);
  if (exp === null) {
    return fail("STATE");
  }
  booking.active = false;
  exp.seats += booking.qty;
  exp.booked -= booking.qty;
  hist.push({ kind: "cancel", eid: exp.eid, bid: booking.bid, booking: booking.clone() });
  return ["OK CANCEL " + booking.bid];
}

function review(store, hist, tokens) {
  if (tokens.length !== 3) {
    return fail("ARGS");
  }
  const rating = parseInteger(tokens[2], 0, 10000);
  if (rating === null) {
    return fail("ARGS");
  }
  const exp = store.find(tokens[1]);
  if (exp === null) {
    return fail("NOTFOUND");
  }
  const oldRating = exp.rating;
  const oldReviews = exp.reviews;
  exp.rating = Math.floor((exp.rating * exp.reviews + rating) / (exp.reviews + 1));
  exp.reviews += 1;
  hist.push({ kind: "review", eid: exp.eid, oldRating, oldReviews });
  return ["OK REVIEW " + exp.eid + " " + exp.rating + " " + exp.reviews];
}

function pref(store, hist, tokens) {
  if (tokens.length !== 3) {
    return fail("ARGS");
  }
  if (!validCategory(tokens[1])) {
    return fail("ARGS");
  }
  const weight = parseInteger(tokens[2], 0, 10000);
  if (weight === null) {
    return fail("ARGS");
  }
  const cat = tokens[1];
  const old = store.prefs[cat];
  store.prefs[cat] = weight;
  hist.push({ kind: "pref", cat, old });
  return ["OK PREF " + cat + " " + weight];
}

module.exports = { add, update, del, book, cancel, review, pref };
