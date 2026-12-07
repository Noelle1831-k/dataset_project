"use strict";

const { Fault, intIn, tokenIn } = require("./lexer");

const SPEED_MIN = 100;
const SPEED_MAX = 400;
const ACCEL_MIN = 10;
const ACCEL_MAX = 100;
const GRIP_MIN = 10;
const GRIP_MAX = 100;
const DAMAGE_LIMIT = 100;

const MODE_RULES = {
  push: { scoreBp: 11800, tickPenalty: 0, baseDamage: 16 },
  steady: { scoreBp: 10000, tickPenalty: 120, baseDamage: 6 },
  eco: { scoreBp: 8800, tickPenalty: 350, baseDamage: 0 },
};

function createCar(carId, speed, accel, grip) {
  return { carId, speed, accel, grip, damage: 0, races: 0, dnf: 0, points: 0, best: 0, tune: 0 };
}

function snapshotCar(car) {
  return Object.assign({}, car);
}

function isRetired(car) {
  return car.damage >= DAMAGE_LIMIT;
}

function buildCar(args) {
  const carId = tokenIn(args.car, 1, 15);
  const speed = intIn(args.speed, SPEED_MIN, SPEED_MAX);
  const accel = intIn(args.accel, ACCEL_MIN, ACCEL_MAX);
  const grip = intIn(args.grip, GRIP_MIN, GRIP_MAX);
  return createCar(carId, speed, accel, grip);
}

function trackSignature(track) {
  let sig = 7;
  for (let index = 0; index < track.length; index += 1) {
    sig = (sig * 31 + track.charCodeAt(index)) % 1000003;
  }
  return sig;
}

function buildResult(car, trackToken, mode) {
  if (isRetired(car)) {
    throw new Fault("RETIRED");
  }
  if (!Object.hasOwn(MODE_RULES, mode)) {
    throw new Fault("ARG");
  }
  const track = tokenIn(trackToken, 2, 12);
  const rule = MODE_RULES[mode];
  const sig = trackSignature(track);
  const trackBp = 9000 + (sig % 21) * 100;
  const raw = car.speed * 2 + car.accel * 3 + car.grip * 4;
  let points = Math.floor((raw * rule.scoreBp) / 10000);
  points = Math.floor((points * trackBp) / 10000);
  const ticks = 2400 + (400 - car.speed) * 2 + (100 - car.accel) * 4
    + (100 - car.grip) * 3 + (sig % 97) * 3 + rule.tickPenalty;
  const added = Math.max(0, rule.baseDamage + (sig % 17) - Math.floor(car.grip / 20));
  const newDamage = Math.min(DAMAGE_LIMIT, car.damage + added);
  const status = newDamage >= DAMAGE_LIMIT ? "DNF" : "FINISH";
  if (status === "DNF") {
    points = 0;
  }
  return {
    result: { carId: car.carId, track, mode, points, ticks, damage: added, status },
    newDamage,
  };
}

function applyResult(car, result, newDamage) {
  car.races += 1;
  car.damage = newDamage;
  if (result.status === "DNF") {
    car.dnf += 1;
  }
  car.points += result.points;
  if (result.points > car.best) {
    car.best = result.points;
  }
}

module.exports = {
  SPEED_MIN, SPEED_MAX, GRIP_MIN, GRIP_MAX, DAMAGE_LIMIT,
  createCar, snapshotCar, isRetired, buildCar, trackSignature, buildResult, applyResult,
};
