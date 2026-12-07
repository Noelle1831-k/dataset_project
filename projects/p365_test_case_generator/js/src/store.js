"use strict";

const MAX_SUITES = 8;
const MAX_CASES = 24;
const MAX_HISTORY = 32;
const MAX_ARITY = 4;
const MAX_WEIGHT = 10000;
const MODULUS = 10007;

function expect_of(args) {
  let acc = 0;
  for (const v of args) {
    const av = v >= 0 ? v : -v;
    const sign = v >= 0 ? 1 : 0;
    acc = (acc * 131 + av + sign * 3 + 7) % MODULUS;
  }
  let t = acc;
  let steps = 0;
  while (t > 0) {
    acc = (acc + (t % 10)) % MODULUS;
    t = Math.floor(t / 10);
    steps += 1;
    if (steps >= 5) {
      break;
    }
  }
  return acc;
}

class Case {
  constructor(cid, kind, weight, args) {
    this.cid = cid;
    this.kind = kind;
    this.weight = weight;
    this.args = args.slice();
    this.expected = expect_of(this.args);
  }

  clone() {
    return new Case(this.cid, this.kind, this.weight, this.args);
  }
}

class Suite {
  constructor(name, arity, lo, hi) {
    this.name = name;
    this.arity = arity;
    this.lo = lo;
    this.hi = hi;
    this.next_id = 1;
    this.cases = [];
  }

  find(cid) {
    for (const c of this.cases) {
      if (c.cid === cid) {
        return c;
      }
    }
    return null;
  }

  new_cid() {
    return "C" + String(this.next_id);
  }

  clone() {
    const s = new Suite(this.name, this.arity, this.lo, this.hi);
    s.next_id = this.next_id;
    s.cases = this.cases.map((c) => c.clone());
    return s;
  }
}

class Store {
  constructor() {
    this.suites = [];
  }

  find(name) {
    for (const s of this.suites) {
      if (s.name === name) {
        return s;
      }
    }
    return null;
  }

  put(suite) {
    if (this.suites.length >= MAX_SUITES) {
      return false;
    }
    this.suites.push(suite);
    return true;
  }

  clone() {
    const out = new Store();
    out.suites = this.suites.map((s) => s.clone());
    return out;
  }
}

module.exports = {
  MAX_SUITES,
  MAX_CASES,
  MAX_HISTORY,
  MAX_ARITY,
  MAX_WEIGHT,
  expect_of,
  Case,
  Suite,
  Store,
};
