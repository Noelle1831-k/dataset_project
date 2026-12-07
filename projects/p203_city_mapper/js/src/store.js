"use strict";

const CAPACITY = 8192;

class Leg {
  constructor(legId, mode, src, dst, dist, dur) {
    this.legId = legId;
    this.mode = mode;
    this.src = src;
    this.dst = dst;
    this.dist = dist;
    this.dur = dur;
  }

  copy() {
    return new Leg(this.legId, this.mode, this.src, this.dst, this.dist, this.dur);
  }
}

class Store {
  constructor() {
    this.legs = new Map();
    this.nextId = 1;
  }

  size() {
    return this.legs.size;
  }

  alloc(mode, src, dst, dist, dur) {
    const leg = new Leg(this.nextId, mode, src, dst, dist, dur);
    this.nextId += 1;
    this.legs.set(leg.legId, leg);
    return leg;
  }

  find(legId) {
    const leg = this.legs.get(legId);
    return leg === undefined ? null : leg;
  }

  drop(legId) {
    const leg = this.legs.get(legId);
    if (leg === undefined) {
      return null;
    }
    this.legs.delete(legId);
    return leg;
  }

  restore(leg) {
    this.legs.set(leg.legId, leg);
  }

  ordered() {
    const keys = Array.from(this.legs.keys()).sort((a, b) => a - b);
    return keys.map((key) => this.legs.get(key));
  }

  byMode(mode) {
    return this.ordered().filter((leg) => leg.mode === mode);
  }

  touch(legId, dist, dur) {
    const leg = this.find(legId);
    if (leg === null) {
      return false;
    }
    leg.dist = dist;
    leg.dur = dur;
    return true;
  }
}

module.exports = { CAPACITY, Leg, Store };
