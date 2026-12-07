"use strict";

const INF = 0;
const CAV = 1;
const ART = 2;
const MAX_CAP = 64;

class Unit {
  constructor(uid, side, kind, x, y, hp, atk, mov) {
    this.uid = uid;
    this.side = side;
    this.kind = kind;
    this.x = x;
    this.y = y;
    this.hp = hp;
    this.atk = atk;
    this.mov = mov;
    this.active = 0;
  }

  score() {
    let base = this.hp * 10 + this.atk * 3 + this.mov * 2;
    if (this.active) {
      base += 5;
    }
    return base;
  }

  snapshot() {
    return [this.uid, this.side, this.kind, this.x, this.y,
      this.hp, this.atk, this.mov, this.active];
  }

  static fromSnapshot(snap) {
    const unit = new Unit(snap[0], snap[1], snap[2], snap[3], snap[4],
      snap[5], snap[6], snap[7]);
    unit.active = snap[8];
    return unit;
  }
}

class Battlefield {
  constructor() {
    this.reset(0, 0, 0, false);
  }

  reset(width, height, capacity, initialized) {
    this.width = width;
    this.height = height;
    this.capacity = capacity;
    this.units = new Map();
    this.order = [];
    this.tick = 0;
    this.kills = 0;
    this.initialized = initialized === true;
  }

  size() {
    return this.order.length;
  }

  get(uid) {
    const unit = this.units.get(uid);
    return unit === undefined ? null : unit;
  }

  exists(uid) {
    return this.units.has(uid);
  }

  add(unit) {
    this.units.set(unit.uid, unit);
    this.order.push(unit.uid);
  }

  remove(uid) {
    if (!this.units.has(uid)) {
      return false;
    }
    this.units.delete(uid);
    const index = this.order.indexOf(uid);
    if (index >= 0) {
      this.order.splice(index, 1);
    }
    return true;
  }

  restore(snap) {
    const unit = Unit.fromSnapshot(snap);
    if (!this.units.has(unit.uid)) {
      this.order.push(unit.uid);
    }
    this.units.set(unit.uid, unit);
  }

  occupants(x, y) {
    let i = 0;
    while (i < this.order.length) {
      const unit = this.get(this.order[i]);
      if (unit !== null && unit.x === x && unit.y === y) {
        return unit;
      }
      i += 1;
    }
    return null;
  }

  live() {
    const out = [];
    for (const uid of this.order) {
      const unit = this.get(uid);
      if (unit !== null) {
        out.push(unit);
      }
    }
    return out;
  }
}

module.exports = { Unit, Battlefield, INF, CAV, ART, MAX_CAP };
