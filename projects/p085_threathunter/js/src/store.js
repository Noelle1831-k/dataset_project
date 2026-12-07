"use strict";

class Event {
  constructor(eid, host, cat, score, ts) {
    this.eid = eid;
    this.host = host;
    this.cat = cat;
    this.score = score;
    this.ts = ts;
  }

  clone() {
    return new Event(this.eid, this.host, this.cat, this.score, this.ts);
  }
}

class Store {
  constructor() {
    this.events = new Map();
    this.history = [];
    this.revision = 0;
  }

  reset() {
    this.events = new Map();
    this.history = [];
    this.revision = 0;
  }

  contains(eid) {
    return this.events.has(eid);
  }

  get(eid) {
    if (!this.events.has(eid)) {
      return undefined;
    }
    return this.events.get(eid);
  }

  add(event) {
    this.events.set(event.eid, event);
    this.revision += 1;
  }

  replace(event) {
    this.events.set(event.eid, event);
    this.revision += 1;
  }

  remove(eid) {
    if (!this.events.has(eid)) {
      return undefined;
    }
    const event = this.events.get(eid);
    this.events.delete(eid);
    return event;
  }

  size() {
    return this.events.size;
  }

  ids() {
    const ordered = Array.from(this.events.keys());
    ordered.sort((a, b) => a - b);
    return ordered;
  }

  values() {
    const rows = [];
    const ordered = this.ids();
    for (let i = 0; i < ordered.length; i += 1) {
      rows.push(this.events.get(ordered[i]));
    }
    return rows;
  }
}

function newStore() {
  return new Store();
}

module.exports = { Event, Store, newStore };
