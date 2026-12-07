"use strict";

const TRACK_LEN = 10000;
const MAX_CARS = 8;
const ENERGY_START = 100;
const STATUS_ACTIVE = "ACTIVE";
const STATUS_FINISHED = "FINISHED";
const STATUS_RETIRED = "RETIRED";

function createRace() {
  return {
    initialized: false,
    track: "none",
    laps: 0,
    tick: 0,
    finishCount: 0,
  };
}

function createCar(carId, name, power, grip) {
  return {
    carId,
    name,
    power,
    grip,
    lane: 0,
    gridded: false,
    dist: 0,
    energy: ENERGY_START,
    status: STATUS_ACTIVE,
    finishTick: -1,
    finishSeq: -1,
  };
}

function tickGain(car, tick) {
  const traffic = ((tick * 13 + car.lane * 7 + car.name.length * 3) % 31) * 2;
  const fatigue = car.energy >= 40 ? 0 : (40 - car.energy) * 3;
  const base = car.power * 6 + car.grip * 3 + (5 - car.lane) * 10 + 35;
  return Math.max(1, base - traffic - fatigue);
}

function energyCost(car) {
  return 1 + Math.floor((car.power * 2 + car.grip) / 100);
}

function applyTick(car, tick, raceLaps) {
  if (car.status !== STATUS_ACTIVE) {
    return false;
  }
  car.energy = Math.max(0, car.energy - energyCost(car));
  car.dist += tickGain(car, tick);
  if (car.dist >= raceLaps * TRACK_LEN) {
    car.dist = raceLaps * TRACK_LEN;
    car.status = STATUS_FINISHED;
    car.finishTick = tick;
    return true;
  }
  return false;
}

function attackReady(attacker, target) {
  if (attacker.status !== STATUS_ACTIVE || target.status !== STATUS_ACTIVE) {
    return "BAD_TARGET";
  }
  const gap = target.dist - attacker.dist;
  if (gap <= 0) {
    return "BAD_TARGET";
  }
  if (gap > 800) {
    return "TOO_FAR";
  }
  if (attacker.energy < 15) {
    return "LOW_ENERGY";
  }
  return null;
}

function carToRecord(car) {
  return Object.assign({}, car);
}

function carFromRecord(record) {
  return Object.assign(createCar("X", "X", 0, 0), record);
}

function raceToRecord(race) {
  return Object.assign({}, race);
}

function raceFromRecord(record) {
  return Object.assign(createRace(), record);
}

module.exports = {
  TRACK_LEN, MAX_CARS, ENERGY_START,
  STATUS_ACTIVE, STATUS_FINISHED, STATUS_RETIRED,
  createRace, createCar, tickGain, energyCost, applyTick, attackReady,
  carToRecord, carFromRecord, raceToRecord, raceFromRecord,
};
