"use strict";

// Bounded undo log with inverse replay against the offer store.

const { restore } = require("./mutations");

const HISTORY_CAP = 5000;

class History {
  constructor(capacity) {
    this.capacity = capacity === undefined ? HISTORY_CAP : capacity;
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  record(rec) {
    if (this.capacity <= 0) {
      return 0;
    }
    if (this.frames.length >= this.capacity) {
      this.frames = this.frames.slice(1);
    }
    this.frames.push(rec);
    return 1;
  }

  peek() {
    if (this.frames.length === 0) {
      return null;
    }
    return this.frames[this.frames.length - 1];
  }

  revertUpdate(store, rec) {
    const offer = store.get(rec.id);
    if (offer === null || rec.before === null) {
      return 0;
    }
    const prior = restore(rec.before);
    offer.base = prior.base;
    offer.ship = prior.ship;
    offer.coupon = prior.coupon;
    offer.stock = prior.stock;
    offer.rating = prior.rating;
    return 1;
  }

  revertAdd(store, rec) {
    if (store.get(rec.id) === null) {
      return 0;
    }
    store.remove(rec.id);
    return 1;
  }

  revertDelete(store, rec) {
    if (store.get(rec.id) !== null) {
      return 0;
    }
    if (rec.before === null) {
      return 0;
    }
    if (store.full()) {
      return 0;
    }
    const offer = restore(rec.before);
    store.put(offer);
    return 1;
  }

  undo(store, count) {
    let applied = 0;
    let steps = 0;
    while (steps < count && this.frames.length > 0) {
      const rec = this.frames.pop();
      steps += 1;
      const kind = rec.kind;
      if (kind === "update") {
        applied += this.revertUpdate(store, rec);
      } else if (kind === "add") {
        applied += this.revertAdd(store, rec);
      } else if (kind === "delete") {
        applied += this.revertDelete(store, rec);
      }
    }
    return applied;
  }

  describe() {
    if (this.frames.length === 0) {
      return "-";
    }
    const rec = this.frames[this.frames.length - 1];
    return String(rec.kind || "?") + ":" + String(rec.id || "?");
  }
}

module.exports = { HISTORY_CAP, History };
