"use strict";

class Store {
  constructor() {
    this.cars = new Map();
    this.events = [];
    this.history = [];
    this.reset(0, 0);
    this.ready = false;
  }

  reset(track, grip) {
    this.ready = true;
    this.track = track;
    this.grip = grip;
    this.pos = 0;
    this.score = 0;
    this.combo = 0;
    this.tire = 0;
    this.seq = 0;
    this.active = null;
    this.cars = new Map();
    this.events = [];
    this.history = [];
  }

  findCar(cid) {
    return this.cars.get(cid);
  }

  orderedCars() {
    return Array.from(this.cars.keys()).sort().map((key) => this.cars.get(key));
  }

  addCar(cid, power, grip) {
    let car = this.findCar(cid);
    let mode = "update";
    if (car === undefined) {
      if (this.cars.size >= 128) {
        return null;
      }
      car = { id: cid, power, grip, best: 0, runs: 0 };
      this.cars.set(cid, car);
      mode = "add";
    } else {
      car.power = power;
      car.grip = grip;
    }
    return { car, mode };
  }

  removeCar(cid) {
    const car = this.findCar(cid);
    if (car === undefined) {
      return false;
    }
    if (this.active === cid) {
      return null;
    }
    this.cars.delete(cid);
    return true;
  }

  makeSnapshot(car) {
    return {
      pos: this.pos, score: this.score, combo: this.combo, tire: this.tire,
      seq: this.seq, eventCount: this.events.length, carId: car.id,
      best: car.best, runs: car.runs,
    };
  }

  pushSnapshot(snapshot) {
    if (this.history.length >= 4096) {
      this.history.shift();
    }
    this.history.push(snapshot);
  }

  restore(snapshot) {
    this.pos = snapshot.pos;
    this.score = snapshot.score;
    this.combo = snapshot.combo;
    this.tire = snapshot.tire;
    this.seq = snapshot.seq;
    this.events.length = snapshot.eventCount;
    const car = this.findCar(snapshot.carId);
    if (car !== undefined) {
      car.best = snapshot.best;
      car.runs = snapshot.runs;
    }
  }
}

module.exports = { Store };
