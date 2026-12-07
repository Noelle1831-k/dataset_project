"use strict";

// Core entity containers, id indexing and bounded history state.

const BUCKETS = 4;
const HISTORY_LIMIT = 64;

class Client {
  constructor(cid, name, risk, capital, goal) {
    this.cid = cid;
    this.name = name;
    this.risk = risk;
    this.capital = capital;
    this.goal = goal;
    this.alloc = [2500, 2500, 2500, 2500];
    this.score = 0;
    this.active = true;
  }

  snapshot() {
    return {
      cid: this.cid,
      name: this.name,
      risk: this.risk,
      capital: this.capital,
      goal: this.goal,
      alloc: [...this.alloc],
      score: this.score,
      active: this.active,
    };
  }
}

class Store {
  constructor() {
    this.tick = 0;
    this.wealth = 0;
    this.capacity = 0;
    this.clients = [];
    this.byId = new Map();
    this.history = [];
  }

  reset(cash, capacity) {
    this.tick = 0;
    this.wealth = cash;
    this.capacity = capacity;
    this.clients = [];
    this.byId = new Map();
    this.history = [];
  }

  find(cid) {
    const found = this.byId.get(cid);
    if (found === undefined) {
      return null;
    }
    return found;
  }

  add(client) {
    this.clients.push(client);
    this.byId.set(client.cid, client);
  }

  activeCount() {
    let total = 0;
    for (const cl of this.clients) {
      if (cl.active) {
        total += 1;
      }
    }
    return total;
  }

  pushHistory(entry) {
    this.history.push(entry);
    while (this.history.length > HISTORY_LIMIT) {
      this.history.shift();
    }
  }

  popHistory() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

module.exports = { BUCKETS, HISTORY_LIMIT, Client, Store };
