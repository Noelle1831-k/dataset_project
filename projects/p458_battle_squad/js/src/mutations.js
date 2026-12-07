"use strict";

const { Unit, addUnit, findUnit, removeUnit, deployedCount, SQUAD_CAP } = require("./store");

function initialize(state) {
  state.clear();
  return "OK INIT";
}

function recruit(state, uid, role, power, armor, hp) {
  if (findUnit(state, uid) !== null) {
    return ["ERR", "DUPLICATE", null];
  }
  const unit = new Unit(uid, role, power, armor, hp);
  if (!addUnit(state, unit)) {
    return ["ERR", "CAPACITY", null];
  }
  return ["OK", "RECRUIT", unit];
}

function dismiss(state, uid) {
  const unit = findUnit(state, uid);
  if (unit === null) {
    return ["ERR", "NO_UNIT", null];
  }
  const snap = unit.snapshot();
  removeUnit(state, uid);
  return ["OK", "DISMISS", snap];
}

function deploy(state, uid) {
  const unit = findUnit(state, uid);
  if (unit === null) {
    return ["ERR", "NO_UNIT", null];
  }
  if (unit.deployed) {
    return ["ERR", "ALREADY_DEPLOYED", null];
  }
  if (deployedCount(state) >= SQUAD_CAP) {
    return ["ERR", "SQUAD_FULL", null];
  }
  unit.deployed = true;
  return ["OK", "DEPLOY", unit];
}

module.exports = {
  initialize,
  recruit,
  dismiss,
  deploy,
};
