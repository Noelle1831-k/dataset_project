"use strict";

const MAX_CARS = 32;

class Car {
  constructor(cid, name, speed, handling, nitro, fuel) {
    this.cid = cid;
    this.name = name;
    this.speed = speed;
    this.handling = handling;
    this.nitro = nitro;
    this.fuel = fuel;
    this.pos = 0;
    this.heat = 0;
    this.busted = false;
    this.finished = false;
    this.order = 0;
  }

  clone() {
    const copy = new Car(this.cid, this.name, this.speed, this.handling,
      this.nitro, this.fuel);
    copy.pos = this.pos;
    copy.heat = this.heat;
    copy.busted = this.busted;
    copy.finished = this.finished;
    copy.order = this.order;
    return copy;
  }

  status() {
    if (this.busted) {
      return "BUSTED";
    }
    if (this.finished) {
      return "FINISHED";
    }
    return "RACING";
  }
}

class Race {
  constructor() {
    this.initialized = false;
    this.track_len = 0;
    this.start_fuel = 0;
    this.heat_limit = 0;
    this.tick = 0;
    this.actions = 0;
    this.nitro_used = 0;
    this.finish_counter = 0;
    this.cars = [];
    this.by_id = new Map();
  }

  reset(trackLen, fuel, heatLimit) {
    this.initialized = true;
    this.track_len = trackLen;
    this.start_fuel = fuel;
    this.heat_limit = heatLimit;
    this.tick = 0;
    this.actions = 0;
    this.nitro_used = 0;
    this.finish_counter = 0;
    this.cars = [];
    this.by_id = new Map();
  }

  snapshot() {
    return {
      initialized: this.initialized,
      track_len: this.track_len,
      start_fuel: this.start_fuel,
      heat_limit: this.heat_limit,
      tick: this.tick,
      actions: this.actions,
      nitro_used: this.nitro_used,
      finish_counter: this.finish_counter,
      cars: this.cars.map((car) => car.clone()),
    };
  }

  restore(state) {
    this.initialized = state.initialized;
    this.track_len = state.track_len;
    this.start_fuel = state.start_fuel;
    this.heat_limit = state.heat_limit;
    this.tick = state.tick;
    this.actions = state.actions;
    this.nitro_used = state.nitro_used;
    this.finish_counter = state.finish_counter;
    this.cars = state.cars.map((car) => car.clone());
    this.reindex();
  }

  reindex() {
    const table = new Map();
    for (const car of this.cars) {
      table.set(car.cid, car);
    }
    this.by_id = table;
  }

  find(cid) {
    if (this.by_id.has(cid)) {
      return this.by_id.get(cid);
    }
    return null;
  }

  add_car(car) {
    this.cars.push(car);
    this.by_id.set(car.cid, car);
  }

  full() {
    return this.cars.length >= MAX_CARS;
  }
}

module.exports = { MAX_CARS, Car, Race };
