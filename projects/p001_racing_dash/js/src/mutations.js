"use strict";

const { DashError, needArgs, parseRanged } = require("./parser");
const { makeCar, Race, LANES, STATUS_CRASHED, STATUS_FINISHED } = require("./store");
const { push } = require("./history");

function validId(token) {
  if (!token || token.length > 24) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const ok = /[A-Za-z0-9_-]/.test(ch);
    if (!ok) {
      return false;
    }
  }
  return true;
}

function cmdInit(world, args) {
  needArgs(args, 1);
  const length = parseRanged(args[0], 1, 100000);
  world.undoStack = [];
  push(world, "INIT");
  world.race = new Race(length);
  return "OK INIT " + String(length);
}

function cmdAddCar(world, args) {
  needArgs(args, 5);
  const race = world.require();
  const carId = args[0];
  if (!validId(carId)) {
    throw new DashError("ERR SYNTAX");
  }
  if (race.has(carId)) {
    throw new DashError("ERR DUP_ID");
  }
  const speed = parseRanged(args[1], 1, 999);
  const boost = parseRanged(args[2], 0, 999);
  const nos = parseRanged(args[3], 0, 999);
  const lane = parseRanged(args[4], 0, LANES - 1);
  push(world, "ADD_CAR");
  race.add(makeCar(carId, speed, boost, nos, lane));
  return "OK ADD_CAR " + carId;
}

function cmdStep(world, args) {
  needArgs(args, 1);
  const count = parseRanged(args[0], 1, 1000);
  const race = world.require();
  push(world, "STEP");
  let moved = 0;
  let tick = 0;
  while (tick < count) {
    tick += 1;
    race.tick += 1;
    for (const car of race.allCars()) {
      if (!(car.status === "RUNNING")) {
        continue;
      }
      const delta = car.nos > 0 ? car.speed + car.boost : car.speed;
      if (car.nos > 0) {
        car.nos -= 1;
      }
      const before = car.pos;
      car.pos += delta;
      if (car.pos >= race.length) {
        car.pos = race.length;
        car.status = STATUS_FINISHED;
      }
      car.ticks += 1;
      moved += car.pos - before;
    }
  }
  return "OK STEP " + String(count) + " " + String(moved);
}

function cmdTraffic(world, args) {
  needArgs(args, 2);
  const lane = parseRanged(args[0], 0, LANES - 1);
  const density = parseRanged(args[1], 1, 9);
  const race = world.require();
  push(world, "TRAFFIC");
  let crashed = 0;
  for (const car of race.laneCars(lane)) {
    if (density >= 2) {
      car.status = STATUS_CRASHED;
      car.traffic_hits += density;
      crashed += 1;
    } else {
      car.traffic_hits += 1;
    }
  }
  return "OK TRAFFIC " + String(lane) + " " + String(crashed);
}

function cmdBoost(world, args) {
  needArgs(args, 2);
  const race = world.require();
  const carId = args[0];
  if (!validId(carId)) {
    throw new DashError("ERR SYNTAX");
  }
  const amount = parseRanged(args[1], 1, 999);
  const car = race.find(carId);
  push(world, "BOOST");
  car.nos = Math.min(car.nos + amount, 9999);
  return "OK BOOST " + carId + " " + String(car.nos);
}

module.exports = { validId, cmdInit, cmdAddCar, cmdStep, cmdTraffic, cmdBoost };
