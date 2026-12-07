"use strict";

const { ParseError } = require("./parser");

const MAX_ROUTES = 200;
const HISTORY_MAX = 512;

class Store {
  constructor() {
    this.routes = new Map();
    this.sequence = 0;
    this.history = [];
  }

  count() {
    return this.routes.size;
  }

  full() {
    return this.routes.size >= MAX_ROUTES;
  }

  has(rid) {
    return this.routes.has(rid);
  }

  get(rid) {
    return this.routes.get(rid);
  }

  need(rid) {
    const leg = this.routes.get(rid);
    if (leg === undefined) {
      throw new ParseError("NOENT");
    }
    return leg;
  }

  ids() {
    return Array.from(this.routes.keys());
  }

  sortedIds() {
    return this.ids().sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
  }

  insert(leg) {
    if (leg.seq === null || leg.seq === undefined) {
      this.sequence += 1;
      leg.seq = this.sequence;
    }
    this.routes.set(leg.id, leg);
    return leg;
  }

  remove(rid) {
    const leg = this.routes.get(rid);
    this.routes.delete(rid);
    return leg;
  }

  record(entry) {
    this.history.push(entry);
    while (this.history.length > HISTORY_MAX) {
      this.history.shift();
    }
  }

  lastEntry() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history[this.history.length - 1];
  }

  dropEntry() {
    if (this.history.length > 0) {
      this.history.pop();
    }
  }
}

module.exports = { Store, MAX_ROUTES, HISTORY_MAX };
