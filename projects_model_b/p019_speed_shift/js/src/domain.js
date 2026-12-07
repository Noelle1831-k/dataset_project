// Domain entities, gear tables and integer physics for Speed Shift.
'use strict';

const GEAR_MIN = 1;
const GEAR_MAX = 8;
const TOP_MIN = 100;
const TOP_MAX = 400;
const ACC_MIN = 1;
const ACC_MAX = 100;
const GRIP_MIN = 1;
const GRIP_MAX = 100;
const LAPS_MIN = 1;
const LAPS_MAX = 20;
const TRACK_MIN = 100;
const TRACK_MAX = 5000;

const ERR = {
  syntax: 'ERR BAD_SYNTAX',
  arg: 'ERR BAD_ARG',
  gear: 'ERR BAD_GEAR',
  dup: 'ERR DUP_ID',
  missing: 'ERR NOT_FOUND',
  over: 'ERR RACE_OVER',
  history: 'ERR NO_HISTORY',
  empty: 'ERR EMPTY',
};

function gearCap(top, gear) {
  return Math.floor((top * gear) / GEAR_MAX);
}

function buildCar(carId, top, accel, grip) {
  return { id: carId, top, accel, grip };
}

function buildEntrant(car) {
  return {
    id: car.id,
    top: car.top,
    accel: car.accel,
    grip: car.grip,
    gear: 1,
    speed: 0,
    dist: 0,
    laps: 0,
    tick: 0,
    finished: false,
  };
}

function effectiveCap(car, gear) {
  const cap = gearCap(car.top, gear);
  const loss = Math.floor((cap * (100 - car.grip)) / 400);
  const value = cap - loss;
  return value > 0 ? value : 0;
}

function advance(car, gear) {
  const prev = car.gear;
  const jump = gear - prev;
  let boost = car.accel * 2;
  const penalty = jump > 1 ? jump : 1;
  boost = Math.floor(boost / penalty);
  if (jump <= -2) boost = 0;
  const cap = effectiveCap(car, gear);
  let speed = car.speed;
  if (cap >= speed) {
    const target = speed + boost;
    speed = target > cap ? cap : target;
  } else {
    const drop = Math.floor(((speed - cap) * car.grip) / 200);
    speed = speed - drop;
    if (speed < cap) speed = cap;
  }
  const covered = Math.floor((speed * 1000) / 3600);
  return { speed, dist: car.dist + covered, gear };
}

function lapsFor(dist, track) {
  return track > 0 ? Math.floor(dist / track) : 0;
}

module.exports = {
  GEAR_MIN, GEAR_MAX, TOP_MIN, TOP_MAX, ACC_MIN, ACC_MAX,
  GRIP_MIN, GRIP_MAX, LAPS_MIN, LAPS_MAX, TRACK_MIN, TRACK_MAX,
  ERR, gearCap, buildCar, buildEntrant, effectiveCap, advance, lapsFor,
};
