"use strict";

const { DashError } = require("./parser");

const STATUS_RUNNING = "RUNNING";
const STATUS_FINISHED = "FINISHED";
const STATUS_CRASHED = "CRASHED";
const LANES = 3;

function makeCar(id, speed, boost, nos, lane) {
  return {
    id,
    speed,
    boost,
    nos,
    lane,
    pos: 0,
    status: STATUS_RUNNING,
    traffic_hits: 0,
    ticks: 0,
  };
}

function isRunning(car) {
  return car.status === STATUS_RUNNING;
}

function isFinished(car) {
  return car.status === STATUS_FINISHED;
}

function isCrashed(car) {
  return car.status === STATUS_CRASHED;
}

function tickDelta(car) {
  const extra = car.nos > 0 ? car.boost : 0;
  return car.speed + extra;
}

class Race {
  constructor(length) {
    this.length = length;
    this.tick = 0;
    this.cars = new Map();
    this.order = [];
  }

  add(car) {
    this.cars.set(car.id, car);
    this.order.push(car.id);
  }

  has(carId) {
    return this.cars.has(carId);
  }

  get(carId) {
    return this.cars.get(carId);
  }

  find(carId) {
    const car = this.cars.get(carId);
    if (car === undefined) {
      throw new DashError("ERR NO_CAR");
    }
    return car;
  }

  count() {
    return this.order.length;
  }

  allCars() {
    return this.order.map((carId) => this.cars.get(carId));
  }

  laneCars(lane) {
    return this.allCars().filter((car) => car.lane === lane && isRunning(car));
  }
}

class World {
  constructor() {
    this.race = null;
    this.undoStack = [];
  }

  started() {
    return this.race !== null;
  }

  require() {
    if (this.race === null) {
      throw new DashError("ERR NO_RACE");
    }
    return this.race;
  }
}

module.exports = {
  STATUS_RUNNING,
  STATUS_FINISHED,
  STATUS_CRASHED,
  LANES,
  makeCar,
  isRunning,
  isFinished,
  isCrashed,
  tickDelta,
  Race,
  World,
};
