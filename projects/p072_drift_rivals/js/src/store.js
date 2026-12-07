"use strict";

// World container with car records and snapshot/restore primitives.

class Car {
  constructor(cid, name, grip, power) {
    this.cid = cid;
    this.name = name;
    this.grip = grip;
    this.power = power;
    this.damage = 0;
    this.best = 0;
    this.runs = 0;
  }

  clone() {
    const other = new Car(this.cid, this.name, this.grip, this.power);
    other.damage = this.damage;
    other.best = this.best;
    other.runs = this.runs;
    return other;
  }
}

class World {
  constructor() {
    this.inited = false;
    this.base = 0;
    this.segments = 0;
    this.runs = 0;
    this.cars = {};
  }

  init(base, segments) {
    this.inited = true;
    this.base = base;
    this.segments = segments;
    this.runs = 0;
    this.cars = {};
  }

  find(cid) {
    const key = String(cid);
    if (Object.prototype.hasOwnProperty.call(this.cars, key)) {
      return this.cars[key];
    }
    return null;
  }

  addCar(cid, name, grip, power) {
    const car = new Car(cid, name, grip, power);
    this.cars[String(cid)] = car;
    return car;
  }

  orderedIds() {
    const ids = Object.keys(this.cars).map((key) => parseInt(key, 10));
    ids.sort((a, b) => a - b);
    return ids;
  }

  snapshot() {
    const saved = {};
    for (const key of Object.keys(this.cars)) {
      saved[key] = this.cars[key].clone();
    }
    return { inited: this.inited, base: this.base,
             segments: this.segments, runs: this.runs, saved };
  }

  restore(snap) {
    this.inited = snap.inited;
    this.base = snap.base;
    this.segments = snap.segments;
    this.runs = snap.runs;
    this.cars = {};
    for (const key of Object.keys(snap.saved)) {
      this.cars[key] = snap.saved[key].clone();
    }
  }

  count() {
    return Object.keys(this.cars).length;
  }

  damagedCount() {
    let total = 0;
    for (const cid of this.orderedIds()) {
      if (this.cars[String(cid)].damage > 0) {
        total += 1;
      }
    }
    return total;
  }
}

module.exports = { Car, World };
