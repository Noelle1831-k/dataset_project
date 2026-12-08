"use strict";

const MODES = ["BUS", "TRAIN", "CAR", "WALK", "BIKE"];
const MODE_CLASS = {
  BUS: "PUBLIC",
  TRAIN: "PUBLIC",
  CAR: "PRIVATE",
  WALK: "ACTIVE",
  BIKE: "ACTIVE",
};
const LIMITS = {
  dist: { min: 1, max: 1000000 },
  dur: { min: 1, max: 100000 },
  cost: { min: 0, max: 10000000 },
};
const SCORE_CAP = 10000;

function createRoute(rid, mode, dist, dur, cost) {
  return { rid, mode, dist_m: dist, dur_min: dur, cost_cents: cost };
}

function readField(route, name) {
  if (name === "dist") {
    return route.dist_m;
  }
  if (name === "dur") {
    return route.dur_min;
  }
  return route.cost_cents;
}

function assignField(route, name, value) {
  if (name === "dist") {
    route.dist_m = value;
  } else if (name === "dur") {
    route.dur_min = value;
  } else {
    route.cost_cents = value;
  }
}

function snapshotOf(route) {
  return [route.mode, route.dist_m, route.dur_min, route.cost_cents];
}

function buildRoute(values) {
  return createRoute(values.id, values.mode, values.dist, values.dur, values.cost);
}

function efficiency(route) {
  const denom = route.dur_min * 1000 + route.cost_cents * 10 + 1;
  const raw = Math.floor((route.dist_m * 10000) / denom);
  return raw > SCORE_CAP ? SCORE_CAP : raw;
}

function modeClass(mode) {
  return MODE_CLASS[mode];
}

function invariantOk(route) {
  if (MODES.indexOf(route.mode) < 0) {
    return false;
  }
  for (const name of ["dist", "dur", "cost"]) {
    const value = readField(route, name);
    if (value < LIMITS[name].min || value > LIMITS[name].max) {
      return false;
    }
  }
  return true;
}

function rebuildRoute(rid, snap) {
  return createRoute(rid, snap[0], snap[1], snap[2], snap[3]);
}

module.exports = {
  MODES,
  MODE_CLASS,
  LIMITS,
  SCORE_CAP,
  createRoute,
  readField,
  assignField,
  snapshotOf,
  buildRoute,
  efficiency,
  modeClass,
  invariantOk,
  rebuildRoute,
};
