const { CATEGORIES } = require("./parser");

const MAX_EXP = 256;
const MAX_BOOK = 1024;

class Experience {
  constructor(eid, name, cat, loc, dur, cost, seats, rating) {
    this.eid = eid;
    this.name = name;
    this.cat = cat;
    this.loc = loc;
    this.dur = dur;
    this.cost = cost;
    this.seats = seats;
    this.rating = rating;
    this.reviews = 0;
    this.booked = 0;
    this.active = true;
  }

  clone() {
    const copy = new Experience(this.eid, this.name, this.cat, this.loc,
      this.dur, this.cost, this.seats, this.rating);
    copy.reviews = this.reviews;
    copy.booked = this.booked;
    copy.active = this.active;
    return copy;
  }

  line() {
    return "EXP " + this.eid + " " + this.name + " " + this.cat + " " +
      this.loc + " " + this.dur + " " + this.cost + " " +
      this.rating + " " + this.seats;
  }
}

class Booking {
  constructor(bid, eid, qty, cost) {
    this.bid = bid;
    this.eid = eid;
    this.qty = qty;
    this.cost = cost;
    this.active = true;
  }

  clone() {
    const copy = new Booking(this.bid, this.eid, this.qty, this.cost);
    copy.active = this.active;
    return copy;
  }
}

class Store {
  constructor() {
    this.exps = [];
    this.books = [];
    this.nextBook = 1;
    this.prefs = {};
    for (const cat of CATEGORIES) {
      this.prefs[cat] = 0;
    }
  }

  find(eid) {
    for (const exp of this.exps) {
      if (exp.active && exp.eid === eid) {
        return exp;
      }
    }
    return null;
  }

  findBooking(bid) {
    for (const book of this.books) {
      if (book.active && book.bid === bid) {
        return book;
      }
    }
    return null;
  }

  freeExpSlot() {
    for (let i = 0; i < this.exps.length; i += 1) {
      if (!this.exps[i].active) {
        return i;
      }
    }
    return this.exps.length < MAX_EXP ? this.exps.length : -1;
  }

  put(exp) {
    const slot = this.freeExpSlot();
    if (slot < 0) {
      return false;
    }
    this.exps[slot] = exp;
    return true;
  }

  putBooking(book) {
    if (this.books.length >= MAX_BOOK) {
      return false;
    }
    this.books.push(book);
    return true;
  }
}

module.exports = { Experience, Booking, Store, MAX_EXP, MAX_BOOK };
