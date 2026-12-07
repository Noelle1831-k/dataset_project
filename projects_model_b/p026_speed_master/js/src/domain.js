"use strict";

// Domain entities, invariants and policy cuts for Speed Master.
const CAR_CLASSES = ["gt", "formula", "rally"];
const TIER_CUTS = [
  [20000, "S"],
  [14000, "A"],
  [7000, "B"],
];
const POWER_RANGE = [1, 2000];
const GRIP_RANGE = [0, 10000];
const LENGTH_RANGE = [100, 100000];
const CORNERS_RANGE = [1, 200];
const PAR_RANGE = [1000, 600000];
const TIME_RANGE = [1000, 900000];
const BOOST_RANGE = [0, 10];

function buildCar(ident, klass, power, grip) {
  // Assemble a car after the caller has applied range checks.
  return { ident, klass, power, grip };
}

function buildTrack(ident, length, corners, par) {
  // Assemble a track descriptor.
  return { ident, length, corners, par };
}

function buildLap(car, track, time, boost, clean) {
  // Assemble an immutable lap attempt.
  return { car, track, time, boost, clean };
}

function classify(raw) {
  // Normalise a class token, rejecting unknown garage classes.
  const low = raw.toLowerCase();
  if (CAR_CLASSES.indexOf(low) < 0) {
    throw new Error("BAD_ARG");
  }
  return low;
}

function tierFor(score) {
  // Map a form score onto the public S/A/B/C ladder.
  for (let index = 0; index < TIER_CUTS.length; index += 1) {
    const cut = TIER_CUTS[index];
    if (score >= cut[0]) {
      return cut[1];
    }
  }
  return "C";
}

function formScore(car, cleanLaps, boostTotal) {
  // Integer performance index with an explicit clamp at zero.
  const base = car.power * 12 + Math.floor(car.grip / 50) + cleanLaps * 8;
  const penalty = boostTotal * 3;
  const total = base - penalty;
  if (total < 0) {
    return 0;
  }
  return total;
}

function snapshot(cars, tracks, laps) {
  // Copy registry state so the journal can replay it later.
  return { cars: Object.assign({}, cars), tracks: Object.assign({}, tracks), laps: laps.slice() };
}

module.exports = {
  CAR_CLASSES,
  TIER_CUTS,
  POWER_RANGE,
  GRIP_RANGE,
  LENGTH_RANGE,
  CORNERS_RANGE,
  PAR_RANGE,
  TIME_RANGE,
  BOOST_RANGE,
  buildCar,
  buildTrack,
  buildLap,
  classify,
  tierFor,
  formScore,
  snapshot,
};
