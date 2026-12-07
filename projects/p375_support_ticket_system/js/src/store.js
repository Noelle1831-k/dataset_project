"use strict";

const MAX_TICKETS = 200;

class Ticket {
  constructor(tid, priority, minutes, agent, subject, state) {
    this.tid = tid;
    this.priority = priority;
    this.minutes = minutes;
    this.agent = agent;
    this.subject = subject;
    this.state = state || "OPEN";
    this.escalated = 0;
  }

  copy() {
    const other = new Ticket(this.tid, this.priority, this.minutes, this.agent, this.subject, this.state);
    other.escalated = this.escalated;
    return other;
  }
}

class Store {
  constructor(capacity) {
    this.capacity = capacity || MAX_TICKETS;
    this.items = [];
    this.seq = 0;
    this.commands = 0;
  }

  count() {
    return this.items.length;
  }

  find(tid) {
    for (let i = 0; i < this.items.length; i += 1) {
      if (this.items[i].tid === tid) {
        return this.items[i];
      }
    }
    return null;
  }

  add(item) {
    if (this.items.length >= this.capacity) {
      return false;
    }
    this.items.push(item);
    this.seq += 1;
    return true;
  }

  removeState(state) {
    const kept = [];
    let removed = 0;
    for (const item of this.items) {
      if (item.state === state) {
        removed += 1;
      } else {
        kept.push(item);
      }
    }
    this.items = kept;
    return removed;
  }

  snapshot() {
    return this.items.map((item) => item.copy());
  }

  restore(snapshot) {
    this.items = snapshot.map((item) => item.copy());
  }
}

module.exports = { MAX_TICKETS, Ticket, Store };
