"use strict";

const MAX_TARGETS = 64;
const MAX_HISTORY = 128;
const ACTIVE = 0;
const NEUTRALIZED = 1;

function createState() {
  return {
    initialized: false, wind: 0, visibility: 100, ammo: 10, alert: 0,
    score: 0, shots: 0, hits: 0, failed: 0, targets: [],
  };
}

function resetState(state) {
  const fresh = createState();
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, fresh);
}

function cloneState(state) {
  const copy = Object.assign({}, state);
  copy.targets = state.targets.map((target) => Object.assign({}, target));
  return copy;
}

function findTarget(state, targetId) {
  for (let index = 0; index < state.targets.length; index += 1) {
    if (state.targets[index].id === targetId) {
      return index;
    }
  }
  return -1;
}

function addTarget(state, targetId, priority, distance, value) {
  if (state.targets.length >= MAX_TARGETS) {
    return -1;
  }
  state.targets.push({
    id: targetId, priority, distance, value, status: ACTIVE,
  });
  return state.targets.length - 1;
}

function activeCount(state) {
  let total = 0;
  for (const target of state.targets) {
    if (target.status === ACTIVE) {
      total += 1;
    }
  }
  return total;
}

function neutralizedCount(state) {
  let total = 0;
  for (const target of state.targets) {
    if (target.status === NEUTRALIZED) {
      total += 1;
    }
  }
  return total;
}

function valueTotal(state) {
  let total = 0;
  for (const target of state.targets) {
    total += target.value;
  }
  return total;
}

function activeValue(state) {
  let total = 0;
  for (const target of state.targets) {
    if (target.status === ACTIVE) {
      total += target.value;
    }
  }
  return total;
}

module.exports = {
  MAX_TARGETS, MAX_HISTORY, ACTIVE, NEUTRALIZED, createState, resetState,
  cloneState, findTarget, addTarget, activeCount, neutralizedCount, valueTotal,
  activeValue,
};
