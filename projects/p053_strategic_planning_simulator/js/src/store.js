"use strict";

function makeUnit(uid, name, kind, power, cost) {
  return { uid, name, kind, power, cost, status: "ACTIVE" };
}

function cloneUnit(unit) {
  return {
    uid: unit.uid,
    name: unit.name,
    kind: unit.kind,
    power: unit.power,
    cost: unit.cost,
    status: unit.status,
  };
}

function isLive(unit) {
  return unit.status !== "RETIRED";
}

class Store {
  constructor() {
    this.tick = 0;
    this.budget = 0;
    this.units = new Map();
  }

  reset(budget) {
    this.tick = 0;
    this.budget = budget;
    this.units = new Map();
  }

  add(unit) {
    this.units.set(unit.uid, unit);
  }

  get(uid) {
    if (!this.units.has(uid)) {
      return null;
    }
    return this.units.get(uid);
  }

  has(uid) {
    return this.units.has(uid);
  }

  remove(uid) {
    if (!this.units.has(uid)) {
      return false;
    }
    this.units.delete(uid);
    return true;
  }

  ids() {
    const keys = [];
    for (const key of this.units.keys()) {
      keys.push(key);
    }
    keys.sort();
    return keys;
  }

  liveIds() {
    const out = [];
    for (const uid of this.ids()) {
      if (isLive(this.units.get(uid))) {
        out.push(uid);
      }
    }
    return out;
  }

  countStatus(status) {
    let total = 0;
    for (const unit of this.units.values()) {
      if (unit.status === status) {
        total += 1;
      }
    }
    return total;
  }

  snapshot() {
    const payload = new Map();
    for (const uid of this.ids()) {
      payload.set(uid, cloneUnit(this.units.get(uid)));
    }
    return { tick: this.tick, budget: this.budget, units: payload };
  }

  restore(snap) {
    this.tick = snap.tick;
    this.budget = snap.budget;
    this.units = new Map();
    for (const uid of snap.units.keys()) {
      this.units.set(uid, cloneUnit(snap.units.get(uid)));
    }
  }
}

module.exports = { makeUnit, cloneUnit, isLive, Store };
