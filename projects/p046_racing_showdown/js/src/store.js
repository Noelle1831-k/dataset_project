"use strict";

const parser = require("./parser");

class Car {
  constructor(cid, klass, power, grip, weight) {
    this.cid = cid;
    this.klass = klass;
    this.power = power;
    this.grip = grip;
    this.weight = weight;
    this.level = 0;
    this.slots = 0;
  }

  effective() {
    let power = this.power + 2 * this.level;
    if (this.klass === "formula") {
      power += 3 * this.level;
    }
    let grip = this.grip + this.level;
    let mass = this.weight - 2 * this.level;
    if (mass < 1) {
      mass = 1;
    }
    return [power, grip, mass];
  }
}

class Garage {
  constructor() {
    this.cars = new Map();
    this.races = [];
  }

  get(cid) {
    if (this.cars.has(cid)) {
      return this.cars.get(cid);
    }
    return null;
  }

  insert(car) {
    this.cars.set(car.cid, car);
  }

  remove(cid) {
    if (this.cars.has(cid)) {
      this.cars.delete(cid);
      return true;
    }
    return false;
  }

  addRace(record) {
    this.races.push(record);
  }

  popRace() {
    if (this.races.length === 0) {
      return null;
    }
    return this.races.pop();
  }

  dropRaces(cid) {
    const kept = [];
    let dropped = 0;
    for (let i = 0; i < this.races.length; i += 1) {
      if (this.races[i].id === cid) {
        dropped += 1;
      } else {
        kept.push(this.races[i]);
      }
    }
    this.races = kept;
    return dropped;
  }

  sortedCars() {
    const keys = Array.from(this.cars.keys());
    keys.sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
    const cars = [];
    for (let i = 0; i < keys.length; i += 1) {
      cars.push(this.cars.get(keys[i]));
    }
    return cars;
  }

  totals() {
    let upgrades = 0;
    let feats = 0;
    this.cars.forEach((car) => {
      upgrades += car.level;
      feats += car.slots;
    });
    return [this.cars.size, this.races.length, upgrades, feats];
  }
}

function buildCar(args) {
  if (args.length !== 5) {
    return { car: null, code: "BAD_ARG" };
  }
  const cid = args[0];
  const klass = args[1];
  if (!parser.validId(cid)) {
    return { car: null, code: "BAD_ID" };
  }
  if (!parser.validClass(klass)) {
    return { car: null, code: "BAD_CLASS" };
  }
  const power = parser.parseInteger(args[2]);
  const grip = parser.parseInteger(args[3]);
  const weight = parser.parseInteger(args[4]);
  if (!parser.inRange(power, 1, 999)) {
    return { car: null, code: "BAD_ATTR" };
  }
  if (!parser.inRange(grip, 1, 999)) {
    return { car: null, code: "BAD_ATTR" };
  }
  if (!parser.inRange(weight, 1, 999)) {
    return { car: null, code: "BAD_ATTR" };
  }
  return { car: new Car(cid, klass, power, grip, weight), code: null };
}

module.exports = { Car, Garage, buildCar };
