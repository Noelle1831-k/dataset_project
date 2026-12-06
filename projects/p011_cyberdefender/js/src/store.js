"use strict";

class Event {
  constructor(eid, src, sev, conf) {
    this.eid = eid;
    this.src = src;
    this.sev = sev;
    this.conf = conf;
    this.count = 1;
    this.tags = [];
  }

  copy() {
    const clone = new Event(this.eid, this.src, this.sev, this.conf);
    clone.count = this.count;
    clone.tags = this.tags.slice();
    return clone;
  }

  bump() {
    if (this.count < 9) {
      this.count += 1;
    }
    return this.count;
  }
}

class Store {
  constructor() {
    this.events = {};
    this.order = [];
    this.history = [];
    this.cap = 32;
    this.limit = 400;
  }

  get(eid) {
    return Object.prototype.hasOwnProperty.call(this.events, eid)
      ? this.events[eid]
      : undefined;
  }

  add(ev) {
    this.events[ev.eid] = ev;
    this.order.push(ev.eid);
  }

  remove(eid) {
    delete this.events[eid];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] === eid) {
        this.order.splice(i, 1);
        break;
      }
    }
  }

  total() {
    return this.order.length;
  }
}

module.exports = { Event, Store };
