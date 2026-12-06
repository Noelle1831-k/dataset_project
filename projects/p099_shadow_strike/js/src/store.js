"use strict";

function makeTarget(tid, zone, difficulty, value) {
  return {
    tid,
    zone,
    difficulty,
    value,
    status: 0,
    attempts: 0,
  };
}

function newState() {
  return {
    targets: new Map(),
    score: 0,
    alert: 0,
    turn: 0,
    combo: 0,
  };
}

function resetState(state) {
  state.targets = new Map();
  state.score = 0;
  state.alert = 0;
  state.turn = 0;
  state.combo = 0;
}

function findTarget(state, tid) {
  return state.targets.get(tid);
}

function addTarget(state, tid, zone, difficulty, value) {
  const target = makeTarget(tid, zone, difficulty, value);
  state.targets.set(tid, target);
  return target;
}

function removeTarget(state, tid) {
  state.targets.delete(tid);
}

function copyTarget(target) {
  return {
    tid: target.tid,
    zone: target.zone,
    difficulty: target.difficulty,
    value: target.value,
    status: target.status,
    attempts: target.attempts,
  };
}

function statusName(target) {
  return target.status === 0 ? "active" : "down";
}

module.exports = {
  makeTarget,
  newState,
  resetState,
  findTarget,
  addTarget,
  removeTarget,
  copyTarget,
  statusName,
};
