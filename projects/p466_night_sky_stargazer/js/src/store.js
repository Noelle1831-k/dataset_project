"use strict";

class Star {
  constructor(sid, name, mag, ra, dec, cons) {
    this.sid = sid;
    this.name = name;
    this.mag = mag;
    this.ra = ra;
    this.dec = dec;
    this.cons = cons;
  }

  clone() {
    return new Star(this.sid, this.name, this.mag, this.ra, this.dec, this.cons);
  }

  sameAs(other) {
    if (other === null || other === undefined) {
      return false;
    }
    return this.mag === other.mag && this.ra === other.ra
      && this.dec === other.dec && this.cons === other.cons;
  }
}

class Action {
  constructor(kind, star, previous) {
    this.kind = kind;
    this.star = star;
    this.previous = previous;
  }
}

class Store {
  constructor() {
    this.stars = new Map();
    this.journal = [];
    this.consCache = null;
  }

  size() {
    return this.stars.size;
  }

  get(sid) {
    if (this.stars.has(sid)) {
      return this.stars.get(sid);
    }
    return null;
  }

  put(star) {
    this.stars.set(star.sid, star);
    this.consCache = null;
  }

  drop(sid) {
    if (!this.stars.has(sid)) {
      return false;
    }
    this.stars.delete(sid);
    this.consCache = null;
    return true;
  }

  constellationMap() {
    if (this.consCache === null) {
      const table = new Map();
      for (const star of this.stars.values()) {
        let bucket = table.get(star.cons);
        if (bucket === undefined) {
          bucket = [];
          table.set(star.cons, bucket);
        }
        bucket.push(star.sid);
      }
      this.consCache = table;
    }
    return this.consCache;
  }

  idsFor(cons) {
    if (cons === "*") {
      const all = [];
      for (const sid of this.stars.keys()) {
        all.push(sid);
      }
      all.sort();
      return all;
    }
    const table = this.constellationMap();
    const bucket = table.get(cons);
    if (bucket === undefined) {
      return [];
    }
    const copy = bucket.slice();
    copy.sort();
    return copy;
  }
}

module.exports = {
  Star: Star,
  Action: Action,
  Store: Store,
};
