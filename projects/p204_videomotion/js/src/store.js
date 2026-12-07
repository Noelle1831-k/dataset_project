"use strict";

class Event {
  constructor(ident, start, end, score) {
    this.ident = ident;
    this.start = start;
    this.end = end;
    this.score = score;
  }

  duration() {
    return this.end - this.start;
  }

  copy() {
    return new Event(this.ident, this.start, this.end, this.score);
  }
}

class Store {
  constructor() {
    this.events = new Map();
  }

  count() {
    return this.events.size;
  }

  get(ident) {
    return this.events.get(ident);
  }

  contains(ident) {
    return this.events.has(ident);
  }

  addEvent(event) {
    if (this.events.has(event.ident)) {
      return false;
    }
    this.events.set(event.ident, event);
    return true;
  }

  replaceEvent(event) {
    if (!this.events.has(event.ident)) {
      return false;
    }
    this.events.set(event.ident, event);
    return true;
  }

  removeEvent(ident) {
    if (!this.events.has(ident)) {
      return false;
    }
    this.events.delete(ident);
    return true;
  }

  allEvents() {
    const keys = Array.from(this.events.keys()).sort((a, b) => a - b);
    const result = [];
    for (const key of keys) {
      result.push(this.events.get(key));
    }
    return result;
  }
}

module.exports = { Event, Store };
