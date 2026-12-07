"use strict";

const CAPACITY = 64;
const MAX_HISTORY = 32;

class Rule {
  constructor(rid, name, sev, cat, hits) {
    this.rid = rid;
    this.name = name;
    this.sev = sev;
    this.cat = cat;
    this.hits = hits;
    this.en = 1;
  }

  clone() {
    const copy = new Rule(this.rid, this.name, this.sev, this.cat, this.hits);
    copy.en = this.en;
    return copy;
  }

  risk() {
    return this.sev * 10 + this.hits * 2 + this.en * 50;
  }

  weight() {
    return this.sev * 7 + this.hits * 3 + 20;
  }
}

class Store {
  constructor() {
    this.rules = new Map();
    this.history = [];
    this.seq = 0;
  }

  size() {
    return this.rules.size;
  }

  get(rid) {
    if (!this.rules.has(rid)) {
      return undefined;
    }
    return this.rules.get(rid);
  }

  ids() {
    const keys = Array.from(this.rules.keys());
    keys.sort((left, right) => left - right);
    return keys;
  }

  ordered() {
    const result = [];
    for (const rid of this.ids()) {
      result.push(this.rules.get(rid));
    }
    return result;
  }

  snapshot() {
    const state = new Map();
    for (const rid of this.rules.keys()) {
      state.set(rid, this.rules.get(rid).clone());
    }
    if (this.history.length >= MAX_HISTORY) {
      this.history.shift();
    }
    this.history.push(state);
    this.seq += 1;
    return this.seq;
  }

  restore() {
    if (this.history.length === 0) {
      return -1;
    }
    const state = this.history.pop();
    this.rules = state;
    return state.size;
  }
}

module.exports = { CAPACITY, MAX_HISTORY, Rule, Store };
