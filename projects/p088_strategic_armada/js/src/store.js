"use strict";

const SECTOR_MIN = 0;
const SECTOR_MAX = 9;
const POWER_CAP = 400;
const MAX_CREDITS = 1000000;
const MAX_FUEL = 1000000;

const CLASS_TABLE = {
  SCOUT: { cost: 100, power: 12, hull: 20, fuel: 1 },
  CRUISER: { cost: 250, power: 30, hull: 45, fuel: 2 },
  DREAD: { cost: 600, power: 70, hull: 90, fuel: 4 },
};
const CLASS_ORDER = ["SCOUT", "CRUISER", "DREAD"];

function class_spec(cls) {
  if (cls === null || cls === undefined) {
    return null;
  }
  if (!Object.prototype.hasOwnProperty.call(CLASS_TABLE, cls)) {
    return null;
  }
  return CLASS_TABLE[cls];
}

class Ship {
  constructor(sid, cls, power, hull, sector) {
    this.sid = sid;
    this.cls = cls;
    this.power = power;
    this.hull = hull;
    this.sector = sector;
    this.upgrades = 0;
  }

  as_tuple() {
    return [this.sid, this.cls, this.power, this.hull, this.sector, this.upgrades];
  }
}

class Armada {
  constructor() {
    this.ready = false;
    this.credits = 0;
    this.fuel = 0;
    this.destroyed = 0;
    this.ships = new Map();
  }

  reset(credits, fuel) {
    this.ready = true;
    this.credits = credits;
    this.fuel = fuel;
    this.destroyed = 0;
    this.ships = new Map();
  }

  find(sid) {
    if (!this.ships.has(sid)) {
      return null;
    }
    return this.ships.get(sid);
  }

  add(ship) {
    this.ships.set(ship.sid, ship);
  }

  remove(sid) {
    if (this.ships.has(sid)) {
      this.ships.delete(sid);
      return true;
    }
    return false;
  }

  ordered_ids() {
    const ids = [];
    for (const sid of this.ships.keys()) {
      ids.push(sid);
    }
    ids.sort();
    return ids;
  }

  count() {
    return this.ships.size;
  }

  snapshot() {
    const body = [];
    for (const sid of this.ordered_ids()) {
      body.push(this.ships.get(sid).as_tuple());
    }
    return [this.credits, this.fuel, this.destroyed, body];
  }

  restore(snap) {
    this.credits = snap[0];
    this.fuel = snap[1];
    this.destroyed = snap[2];
    this.ships = new Map();
    this.ready = true;
    for (const row of snap[3]) {
      const ship = new Ship(row[0], row[1], row[2], row[3], row[4]);
      ship.upgrades = row[5];
      this.ships.set(ship.sid, ship);
    }
  }
}

module.exports = {
  SECTOR_MIN,
  SECTOR_MAX,
  POWER_CAP,
  MAX_CREDITS,
  MAX_FUEL,
  CLASS_TABLE,
  CLASS_ORDER,
  class_spec,
  Ship,
  Armada,
};
