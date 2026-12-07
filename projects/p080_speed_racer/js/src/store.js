"use strict";

// Entity containers, capacity limits and snapshot cloning for undo.

const MAX_CARS = 48;
const MAX_RACES = 300;

class Car {
  constructor(cid, hp, mass, grip, mode) {
    this.cid = cid;
    this.hp = hp;
    this.mass = mass;
    this.grip = grip;
    this.mode = mode;
    this.tuned = 0;
  }

  clone() {
    const twin = new Car(this.cid, this.hp, this.mass, this.grip, this.mode);
    twin.tuned = this.tuned;
    return twin;
  }
}

class Race {
  constructor(rid, cid, track, ticks, laps, total) {
    this.rid = rid;
    this.cid = cid;
    this.track = track;
    this.ticks = ticks;
    this.laps = laps;
    this.total = total;
  }

  clone() {
    return new Race(this.rid, this.cid, this.track, this.ticks, this.laps, this.total);
  }
}

class State {
  constructor() {
    this.reset("");
  }

  reset(name) {
    this.name = name;
    this.initialized = false;
    this.cars = Object.create(null);
    this.races = [];
    this.weather = 0;
    this.overrides = [-1, -1, -1, -1];
  }

  clone() {
    const twin = new State();
    twin.name = this.name;
    twin.initialized = this.initialized;
    for (const key of Object.keys(this.cars)) {
      twin.cars[key] = this.cars[key].clone();
    }
    twin.races = this.races.map((race) => race.clone());
    twin.weather = this.weather;
    twin.overrides = this.overrides.slice();
    return twin;
  }

  restore(other) {
    this.name = other.name;
    this.initialized = other.initialized;
    this.cars = Object.create(null);
    for (const key of Object.keys(other.cars)) {
      this.cars[key] = other.cars[key].clone();
    }
    this.races = other.races.map((race) => race.clone());
    this.weather = other.weather;
    this.overrides = other.overrides.slice();
  }
}

function getCar(state, cid) {
  const car = state.cars[cid];
  if (car === undefined) {
    return null;
  }
  return car;
}

function maxRid(state) {
  let best = 0;
  for (let i = 0; i < state.races.length; i += 1) {
    if (state.races[i].rid > best) {
      best = state.races[i].rid;
    }
  }
  return best;
}

function racesFor(state, cid) {
  const rows = [];
  for (let i = 0; i < state.races.length; i += 1) {
    if (state.races[i].cid === cid) {
      rows.push(state.races[i]);
    }
  }
  return rows;
}

module.exports = { MAX_CARS, MAX_RACES, Car, Race, State, getCar, maxRid, racesFor };
