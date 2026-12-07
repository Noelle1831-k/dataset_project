"use strict";

const DEPTS = ["HR", "MARKETING", "OPS", "RND"];
const DEPT_CODES = { HR: 0, MARKETING: 1, OPS: 2, RND: 3 };
const LEVEL_STEP = 100000;
const LEVEL_CAP = 10;
const TICK_BUDGET = 4000;
const HISTORY_LIMIT = 64;
const MAX_MONEY = 1000000000;

function newState() {
  const levels = {};
  const deptInvest = {};
  for (const name of DEPTS) {
    levels[name] = 0;
    deptInvest[name] = 0;
  }
  return {
    initialized: false,
    cash: 0,
    baseRev: 0,
    baseOpex: 0,
    priceBp: 10000,
    ticks: 0,
    totalRev: 0,
    totalOpex: 0,
    invested: 0,
    levels: levels,
    deptInvest: deptInvest,
    nets: [],
    best: 0,
    worst: 0,
  };
}

function levelFor(amount) {
  const level = Math.floor(amount / LEVEL_STEP);
  if (level > LEVEL_CAP) {
    return LEVEL_CAP;
  }
  return level;
}

function validDept(name) {
  return Object.prototype.hasOwnProperty.call(DEPT_CODES, name.toUpperCase());
}

function snapshot(state) {
  const copy = Object.assign({}, state);
  copy.levels = Object.assign({}, state.levels);
  copy.deptInvest = Object.assign({}, state.deptInvest);
  copy.nets = state.nets.slice();
  return copy;
}

function restore(state, saved) {
  const fresh = snapshot(saved);
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, fresh);
}

module.exports = {
  DEPTS,
  DEPT_CODES,
  LEVEL_STEP,
  LEVEL_CAP,
  TICK_BUDGET,
  HISTORY_LIMIT,
  MAX_MONEY,
  newState,
  levelFor,
  validDept,
  snapshot,
  restore,
};
