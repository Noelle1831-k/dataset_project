"use strict";

const SLOT_COUNT = 12;
const MAX_DRAW = 5000;
const MIN_FEE = 1;

class Booking {
  constructor(ident, genre, fee, draw, slot) {
    this.id = ident;
    this.genre = genre;
    this.fee = fee;
    this.draw = draw;
    this.slot = slot;
  }

  value() {
    return Math.floor((this.draw * 1000) / this.fee);
  }

  asTuple() {
    return { id: this.id, genre: this.genre, fee: this.fee, draw: this.draw, slot: this.slot };
  }
}

class Festival {
  constructor() {
    this.reset(0);
  }

  reset(budget) {
    this.initialized = true;
    this.budget = budget;
    this.priceCents = 6000;
    this.reputation = 50;
    this.day = 0;
    this.tickets = 0;
    this.revenueCents = 0;
    this.spent = 0;
    this.bookings = [];
  }

  find(ident) {
    for (let index = 0; index < this.bookings.length; index += 1) {
      if (this.bookings[index].id === ident) {
        return this.bookings[index];
      }
    }
    return null;
  }

  slotOwner(slot) {
    for (let index = 0; index < this.bookings.length; index += 1) {
      if (this.bookings[index].slot === slot) {
        return this.bookings[index];
      }
    }
    return null;
  }

  count() {
    return this.bookings.length;
  }

  drawSum() {
    let total = 0;
    for (let index = 0; index < this.bookings.length; index += 1) {
      total += this.bookings[index].draw;
    }
    return total;
  }

  genreSummary() {
    const counts = {};
    for (let index = 0; index < this.bookings.length; index += 1) {
      const genre = this.bookings[index].genre;
      if (counts[genre] === undefined) {
        counts[genre] = 1;
      } else {
        counts[genre] += 1;
      }
    }
    return counts;
  }

  sortedBySlot(genre) {
    let rows = this.bookings;
    if (genre !== null && genre !== undefined) {
      rows = rows.filter((item) => item.genre === genre);
    }
    return rows.slice().sort((left, right) => left.slot - right.slot);
  }

  snapshot() {
    return {
      day: this.day,
      budget: this.budget,
      priceCents: this.priceCents,
      reputation: this.reputation,
      tickets: this.tickets,
      revenueCents: this.revenueCents,
      spent: this.spent,
      bookings: this.bookings.map((booking) => booking.asTuple())
    };
  }

  restore(snap) {
    this.day = snap.day;
    this.budget = snap.budget;
    this.priceCents = snap.priceCents;
    this.reputation = snap.reputation;
    this.tickets = snap.tickets;
    this.revenueCents = snap.revenueCents;
    this.spent = snap.spent;
    this.bookings = snap.bookings.map((row) =>
      new Booking(row.id, row.genre, row.fee, row.draw, row.slot));
  }
}

module.exports = {
  Booking,
  Festival,
  SLOT_COUNT,
  MAX_DRAW,
  MIN_FEE
};
