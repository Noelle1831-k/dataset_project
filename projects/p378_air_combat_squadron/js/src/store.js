"use strict";

const MAX_CREDITS = 1000000;
const MAX_FUEL = 1000000;

class Plane {
  constructor(pid, cls, atk, defense, speed, cost) {
    this.pid = pid;
    this.cls = cls;
    this.atk = atk;
    this.defense = defense;
    this.speed = speed;
    this.cost = cost;
    this.missions = 0;
    this.kills = 0;
    this.damage = 0;
  }

  power() {
    return this.atk * 3 + this.defense * 2 + this.speed;
  }

  fieldValue(name) {
    if (name === "atk") {
      return this.atk;
    }
    if (name === "def") {
      return this.defense;
    }
    if (name === "speed") {
      return this.speed;
    }
    if (name === "power") {
      return this.power();
    }
    if (name === "missions") {
      return this.missions;
    }
    if (name === "kills") {
      return this.kills;
    }
    return this.damage;
  }

  setField(name, value) {
    if (name === "atk") {
      this.atk = value;
    } else if (name === "def") {
      this.defense = value;
    } else {
      this.speed = value;
    }
  }

  copy() {
    const clone = new Plane(this.pid, this.cls, this.atk, this.defense, this.speed, this.cost);
    clone.missions = this.missions;
    clone.kills = this.kills;
    clone.damage = this.damage;
    return clone;
  }
}

class Squadron {
  constructor() {
    this.reset("none", 0, 0);
  }

  reset(name, credits, fuel) {
    this.name = name;
    this.credits = credits;
    this.fuel = fuel;
    this.turn = 0;
    this.active = true;
    this.planes = [];
    this.index = new Map();
  }

  find(pid) {
    if (this.index.has(pid)) {
      return this.index.get(pid);
    }
    return null;
  }

  insert(plane) {
    this.planes.push(plane);
    this.index.set(plane.pid, plane);
  }

  count() {
    return this.planes.length;
  }

  totalPower() {
    let total = 0;
    for (const plane of this.planes) {
      total += plane.power();
    }
    return total;
  }

  sortedIds() {
    const ids = [];
    for (const plane of this.planes) {
      ids.push(plane.pid);
    }
    ids.sort();
    return ids;
  }

  snapshot() {
    const planes = [];
    for (const plane of this.planes) {
      planes.push(plane.copy());
    }
    return {
      name: this.name,
      credits: this.credits,
      fuel: this.fuel,
      turn: this.turn,
      planes: planes,
    };
  }

  restore(snap) {
    this.name = snap.name;
    this.credits = snap.credits;
    this.fuel = snap.fuel;
    this.turn = snap.turn;
    this.active = true;
    this.planes = [];
    this.index = new Map();
    for (const plane of snap.planes) {
      this.insert(plane.copy());
    }
  }
}

module.exports = { Plane, Squadron, MAX_CREDITS, MAX_FUEL };
