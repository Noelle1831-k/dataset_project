"use strict";

const ROSTER_CAP = 32;
const SQUAD_CAP = 5;

class Unit {
  constructor(uid, role, power, armor, hp) {
    this.uid = uid;
    this.role = role;
    this.power = power;
    this.armor = armor;
    this.hp = hp;
    this.deployed = false;
  }

  snapshot() {
    return {
      uid: this.uid,
      role: this.role,
      power: this.power,
      armor: this.armor,
      hp: this.hp,
      deployed: this.deployed,
    };
  }
}

class State {
  constructor() {
    this.units = [];
  }

  clear() {
    this.units = [];
  }
}

function createState() {
  return new State();
}

function findUnit(state, uid) {
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].uid === uid) {
      return state.units[i];
    }
  }
  return null;
}

function addUnit(state, unit) {
  if (state.units.length >= ROSTER_CAP) {
    return false;
  }
  state.units.push(unit);
  return true;
}

function removeUnit(state, uid) {
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].uid === uid) {
      const unit = state.units[i];
      state.units.splice(i, 1);
      return unit;
    }
  }
  return null;
}

function deployedCount(state) {
  let count = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].deployed) {
      count += 1;
    }
  }
  return count;
}

function restoreUnit(state, snap) {
  const unit = new Unit(snap.uid, snap.role, snap.power, snap.armor, snap.hp);
  unit.deployed = snap.deployed;
  state.units.push(unit);
  return unit;
}

module.exports = {
  ROSTER_CAP,
  SQUAD_CAP,
  Unit,
  State,
  createState,
  findUnit,
  addUnit,
  removeUnit,
  deployedCount,
  restoreUnit,
};
