"use strict";

const {
  SURFACES, WEATHERS, TIRES,
  parseInteger, parseWord, parseCount, inRange, lookup, clamp,
} = require("./parser");
const { seedHash } = require("./store");

const ERR_ARGS = "ERR ARGS";
const ERR_CMD = "ERR CMD";
const ERR_NUM = "ERR NUM";
const ERR_ID = "ERR ID";
const ERR_RANGE = "ERR RANGE";
const ERR_TIRE = "ERR TIRE";
const ERR_STATE = "ERR STATE";
const ERR_DUP = "ERR DUP";
const ERR_FULL = "ERR FULL";
const ERR_NOENT = "ERR NOENT";
const ERR_RETIRED = "ERR RETIRED";
const ERR_FINISHED = "ERR FINISHED";
const ERR_EMPTY = "ERR EMPTY";
const ERR_SURFACE = "ERR SURFACE";
const ERR_WEATHER = "ERR WEATHER";

const READY = 0;
const RACING = 1;
const FINISHED = 2;
const RETIRED = 3;

const GRIP_BASE = [95, 78, 65];
const GRIP_WEATHER = [0, 8, 18];
const GRIP_TIRE = [6, 0, -5];
const SURF_PCT = [100, 92, 80];
const WX_PCT = [100, 90, 78];
const TIRE_PCT = [104, 100, 96];
const SURF_HAZARD = [8, 18, 25];
const WX_HAZARD = [0, 5, 12];

function gripFor(store, tire) {
  const value = GRIP_BASE[store.surface] - GRIP_WEATHER[store.weather] + GRIP_TIRE[tire];
  return clamp(value, 20, 100);
}

function hazardRate(store) {
  return SURF_HAZARD[store.surface] + WX_HAZARD[store.weather];
}

function lcgNext(seed) {
  return (seed * 16807 + 11) % 2147483647;
}

function segmentSeed(store, vid, number) {
  const h = seedHash(vid);
  return (h + store.stageSeed() + number * 7919) % 2147483647;
}

function baseSpeed(power, mass) {
  const value = Math.floor((power * 100) / mass);
  if (value < 1) {
    return 1;
  }
  return value;
}

function doInit(store, tokens) {
  if (!parseCount(tokens, 4, 4)) {
    return [[ERR_ARGS], false];
  }
  const surface = lookup(SURFACES, tokens[1]);
  if (surface < 0) {
    return [[ERR_SURFACE], false];
  }
  const weather = lookup(WEATHERS, tokens[2]);
  if (weather < 0) {
    return [[ERR_WEATHER], false];
  }
  const [length, ok] = parseInteger(tokens[3]);
  if (!ok) {
    return [[ERR_NUM], false];
  }
  if (!inRange(length, 100, 100000)) {
    return [[ERR_RANGE], false];
  }
  store.reset();
  store.initialized = true;
  store.surface = surface;
  store.weather = weather;
  store.length = length;
  const line = `OK INIT ${SURFACES[surface]} ${WEATHERS[weather]} ${length}`;
  return [[line], true];
}

function doAdd(store, tokens) {
  if (!parseCount(tokens, 6, 6)) {
    return [[ERR_ARGS], false];
  }
  if (!store.initialized) {
    return [[ERR_STATE], false];
  }
  if (!parseWord(tokens[1], 16) || !parseWord(tokens[2], 20)) {
    return [[ERR_ID], false];
  }
  const [power, ok1] = parseInteger(tokens[3]);
  const [mass, ok2] = parseInteger(tokens[4]);
  if (!ok1 || !ok2) {
    return [[ERR_NUM], false];
  }
  const tire = lookup(TIRES, tokens[5]);
  if (tire < 0) {
    return [[ERR_TIRE], false];
  }
  if (!inRange(power, 50, 900) || !inRange(mass, 500, 2500)) {
    return [[ERR_RANGE], false];
  }
  if (store.find(tokens[1]) >= 0) {
    return [[ERR_DUP], false];
  }
  const vehicle = {
    vid: tokens[1],
    name: tokens[2],
    power,
    mass,
    tire,
    damage: 0,
    done: 0,
    total_ms: 0,
    status: READY,
  };
  if (!store.add(vehicle)) {
    return [[ERR_FULL], false];
  }
  return [[`OK ADD ${tokens[1]}`], true];
}

function doDel(store, tokens) {
  if (!parseCount(tokens, 2, 2)) {
    return [[ERR_ARGS], false];
  }
  if (!store.remove(tokens[1])) {
    return [[ERR_NOENT], false];
  }
  return [[`OK DEL ${tokens[1]}`], true];
}

function doRun(store, tokens) {
  if (!parseCount(tokens, 4, 4)) {
    return [[ERR_ARGS], false];
  }
  const [throttle, ok1] = parseInteger(tokens[2]);
  const [segments, ok2] = parseInteger(tokens[3]);
  if (!ok1 || !ok2) {
    return [[ERR_NUM], false];
  }
  if (!store.initialized) {
    return [[ERR_STATE], false];
  }
  const index = store.find(tokens[1]);
  if (index < 0) {
    return [[ERR_NOENT], false];
  }
  if (!inRange(throttle, 0, 100) || !inRange(segments, 1, 20)) {
    return [[ERR_RANGE], false];
  }
  const vehicle = store.vehicles[index];
  if (vehicle.status === RETIRED) {
    return [[ERR_RETIRED], false];
  }
  if (vehicle.status === FINISHED) {
    return [[ERR_FINISHED], false];
  }
  const remaining = store.segmentsCap() - vehicle.done;
  if (remaining <= 0) {
    return [[ERR_FINISHED], false];
  }
  if (segments > remaining) {
    return [[ERR_RANGE], false];
  }
  const grip = gripFor(store, vehicle.tire);
  const hazard = hazardRate(store);
  const vBase = baseSpeed(vehicle.power, vehicle.mass);
  const eff = throttle < grip ? throttle : grip;
  const wheelspin = throttle > grip ? throttle - grip : 0;
  const beforeMs = vehicle.total_ms;
  let ran = 0;
  while (ran < segments) {
    const number = vehicle.done + ran + 1;
    const s0 = segmentSeed(store, vehicle.vid, number);
    const r0 = lcgNext(s0);
    const vary = 100 - (r0 % 11);
    let num = vBase * SURF_PCT[store.surface] * WX_PCT[store.weather];
    num = num * TIRE_PCT[vehicle.tire] * eff * vary;
    let speed = Math.floor(num / 10000000000);
    if (speed < 1) {
      speed = 1;
    }
    let dt = Math.floor(100000 / speed);
    let dmg = Math.floor(wheelspin / 8);
    const r1 = lcgNext(r0);
    if (r1 % 100 < hazard) {
      const r2 = lcgNext(r1);
      dt += 200 + (r2 % 1301);
      const r3 = lcgNext(r2);
      dmg += 5 + (r3 % 15);
    }
    vehicle.total_ms += dt;
    vehicle.damage += dmg;
    ran += 1;
    if (vehicle.damage >= 100) {
      vehicle.damage = 100;
      vehicle.status = RETIRED;
      break;
    }
  }
  vehicle.done += ran;
  if (vehicle.status === READY) {
    vehicle.status = RACING;
  }
  const lines = [`OK RUN ${vehicle.vid} ${ran} ${vehicle.total_ms - beforeMs} ${vehicle.damage} ${vehicle.total_ms}`];
  if (vehicle.status === RETIRED) {
    lines.push(`RETIRE ${vehicle.vid} ${vehicle.total_ms}`);
  } else if (vehicle.done >= store.segmentsCap()) {
    vehicle.status = FINISHED;
    lines.push(`FINISH ${vehicle.vid} ${vehicle.total_ms}`);
  }
  return [lines, true];
}

module.exports = {
  ERR_ARGS, ERR_CMD, ERR_NUM, ERR_ID, ERR_RANGE, ERR_TIRE, ERR_STATE,
  ERR_DUP, ERR_FULL, ERR_NOENT, ERR_RETIRED, ERR_FINISHED, ERR_EMPTY,
  ERR_SURFACE, ERR_WEATHER, READY, RACING, FINISHED, RETIRED,
  gripFor, hazardRate, lcgNext, segmentSeed, baseSpeed,
  doInit, doAdd, doDel, doRun,
};
