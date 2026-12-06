"use strict";

const { LEVEL_CAP } = require("./parser");

class Exercise {
  constructor(exid, name, muscle, equip, intensity, minutes, sets, cal) {
    this.exid = exid;
    this.name = name;
    this.muscle = muscle;
    this.equip = equip;
    this.intensity = intensity;
    this.minutes = minutes;
    this.sets = sets;
    this.cal = cal;
  }

  snapshot() {
    return {
      exid: this.exid,
      name: this.name,
      muscle: this.muscle,
      equip: this.equip,
      intensity: this.intensity,
      minutes: this.minutes,
      sets: this.sets,
      cal: this.cal
    };
  }
}

class Log {
  constructor(day, exid, minutes, kcal) {
    this.day = day;
    this.exid = exid;
    this.minutes = minutes;
    this.kcal = kcal;
  }
}

class Store {
  constructor() {
    this.exercises = {};
    this.logs = [];
    this.history = [];
    this.goal = null;
    this.level = 0;
    this.equip = 0;
  }

  add(ex) {
    this.exercises[ex.exid] = ex;
    return true;
  }

  get(exid) {
    if (!Object.prototype.hasOwnProperty.call(this.exercises, exid)) {
      return null;
    }
    return this.exercises[exid];
  }

  remove(exid) {
    if (!Object.prototype.hasOwnProperty.call(this.exercises, exid)) {
      return false;
    }
    delete this.exercises[exid];
    return true;
  }

  sortedIds() {
    const ids = Object.keys(this.exercises);
    ids.sort();
    return ids;
  }

  setGoal(goal, level, equip) {
    this.goal = goal;
    this.level = level;
    this.equip = equip;
  }

  intensityCap() {
    if (this.level === 0) {
      return 5;
    }
    const cap = LEVEL_CAP[this.level];
    return cap === undefined ? 5 : cap;
  }

  eligible() {
    const cap = this.intensityCap();
    const ids = this.sortedIds();
    const picked = [];
    let i = 0;
    while (i < ids.length) {
      const ex = this.exercises[ids[i]];
      if (ex.intensity <= cap) {
        if (ex.equip === 0 || ex.equip === this.equip) {
          picked.push(ex);
        }
      }
      i += 1;
    }
    return picked;
  }
}

module.exports = { Exercise, Log, Store };
