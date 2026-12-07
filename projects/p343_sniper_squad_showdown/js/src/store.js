"use strict";

const MAX_SNIPERS = 24;
const MAX_TARGETS = 32;

const RIFLE_PREP = { M24: 2, AWM: 3, SR25: 1 };
const RIFLE_ACC = { M24: 10, AWM: 18, SR25: 4 };

function newState() {
  return {
    mission: "",
    difficulty: 0,
    tick_limit: 0,
    tick: 0,
    alert: 0,
    status: "IDLE",
    snipers: [],
    targets: [],
  };
}

function makeSniper(sid, skill, rifle, x, y) {
  return {
    id: sid,
    skill: skill,
    rifle: rifle,
    x: x,
    y: y,
    ammo: 5 + Math.floor(skill / 20),
    kills: 0,
    misses: 0,
    score: 0,
    status: "READY",
    planned: false,
    target: "",
    approach: "",
    prep: 0,
    prep0: 0,
  };
}

function makeTarget(tid, x, y, value, armor) {
  return { id: tid, x: x, y: y, value: value, armor: armor, state: "ACTIVE" };
}

function findSniper(state, sid) {
  for (let i = 0; i < state.snipers.length; i += 1) {
    if (state.snipers[i].id === sid) {
      return state.snipers[i];
    }
  }
  return null;
}

function findTarget(state, tid) {
  for (let i = 0; i < state.targets.length; i += 1) {
    if (state.targets[i].id === tid) {
      return state.targets[i];
    }
  }
  return null;
}

function addSniper(state, record) {
  if (state.snipers.length >= MAX_SNIPERS) {
    return false;
  }
  state.snipers.push(record);
  return true;
}

function addTarget(state, record) {
  if (state.targets.length >= MAX_TARGETS) {
    return false;
  }
  state.targets.push(record);
  return true;
}

function cloneState(state) {
  const copy = {};
  const keys = Object.keys(state);
  for (let i = 0; i < keys.length; i += 1) {
    const key = keys[i];
    if (key === "snipers" || key === "targets") {
      const rows = [];
      for (let j = 0; j < state[key].length; j += 1) {
        rows.push(Object.assign({}, state[key][j]));
      }
      copy[key] = rows;
    } else {
      copy[key] = state[key];
    }
  }
  return copy;
}

function countTargets(state, wanted) {
  let total = 0;
  for (let i = 0; i < state.targets.length; i += 1) {
    if (state.targets[i].state === wanted) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  MAX_SNIPERS,
  MAX_TARGETS,
  RIFLE_PREP,
  RIFLE_ACC,
  newState,
  makeSniper,
  makeTarget,
  findSniper,
  findTarget,
  addSniper,
  addTarget,
  cloneState,
  countTargets,
};
