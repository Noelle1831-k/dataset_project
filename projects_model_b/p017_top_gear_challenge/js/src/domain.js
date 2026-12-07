"use strict";

const LAP_DISTANCE = 1000;
const SNAPSHOT_LIMIT = 512;

const STATUS_RUNNING = "RUNNING";
const STATUS_FINISHED = "FINISHED";
const STATUS_TIMEOUT = "TIMEOUT";
const STATUS_OUT_OF_FUEL = "OUT_OF_FUEL";
const STATUS_WORN = "WORN";

const MODE_TABLE = {
  eco: { mult: 60, fuelNum: 2, wearDiv: 50, bonus: 4, lat: 0 },
  normal: { mult: 100, fuelNum: 3, wearDiv: 25, bonus: 8, lat: 2 },
  push: { mult: 130, fuelNum: 5, wearDiv: 10, bonus: 15, lat: 5 },
};
const MODE_NAMES = ["eco", "normal", "push"];

function createCar(cid, name, speed, grip, fuel) {
  return {
    cid: cid,
    name: name,
    speed: speed,
    grip: grip,
    cap: fuel,
    dist: 0,
    ticks: 0,
    fuel: fuel,
    wear: 0,
    bonus: 0,
    moves: 0,
    status: STATUS_RUNNING,
  };
}

function createSession(track, laps, limit) {
  return { track: track, laps: laps, limit: limit, moves: 0, undos: 0 };
}

function targetDistance(session) {
  return session.laps * LAP_DISTANCE;
}

function isActive(car) {
  return car.status === STATUS_RUNNING;
}

function snapshotOf(car) {
  return [car.cid, car.dist, car.ticks, car.fuel, car.wear,
    car.bonus, car.moves, car.status];
}

function restoreCar(car, snap) {
  car.dist = snap[1];
  car.ticks = snap[2];
  car.fuel = snap[3];
  car.wear = snap[4];
  car.bonus = snap[5];
  car.moves = snap[6];
  car.status = snap[7];
}

function modeOf(name) {
  return MODE_TABLE[name];
}

function validCar(car) {
  if (car.speed < 10 || car.speed > 400) {
    return false;
  }
  if (car.grip < 0 || car.grip > 100) {
    return false;
  }
  if (car.fuel < 0 || car.fuel > car.cap) {
    return false;
  }
  if (car.wear < 0 || car.wear > 100) {
    return false;
  }
  return car.dist >= 0 && car.ticks >= 0 && car.bonus >= 0;
}

module.exports = {
  LAP_DISTANCE,
  SNAPSHOT_LIMIT,
  STATUS_RUNNING,
  STATUS_FINISHED,
  STATUS_TIMEOUT,
  STATUS_OUT_OF_FUEL,
  STATUS_WORN,
  MODE_TABLE,
  MODE_NAMES,
  createCar,
  createSession,
  targetDistance,
  isActive,
  snapshotOf,
  restoreCar,
  modeOf,
  validCar,
};
