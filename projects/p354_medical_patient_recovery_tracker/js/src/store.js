"use strict";

const { validPlan } = require("./parser");

const LOW_AGE = 0;
const HIGH_AGE = 130;
const LOW_BP = 0;
const HIGH_BP = 10000;
const TIER_CUTS = [[9000, "A"], [7500, "B"], [6000, "C"]];

function makePatient(pid, name, age, plan, adh, phy, fol) {
  return {
    id: pid,
    name: name,
    age: age,
    plan: plan,
    adh: adh,
    phy: phy,
    fol: fol,
  };
}

function scoreOf(record) {
  const total = record.adh * 4 + record.phy * 3 + record.fol * 3;
  return Math.floor(total / 10);
}

function tierOf(score) {
  for (const [cut, letter] of TIER_CUTS) {
    if (score >= cut) {
      return letter;
    }
  }
  return "D";
}

class Store {
  constructor() {
    this.byId = new Map();
    this.order = [];
  }

  size() {
    return this.order.length;
  }

  has(pid) {
    return this.byId.has(pid);
  }

  get(pid) {
    if (!this.byId.has(pid)) {
      return null;
    }
    return this.byId.get(pid);
  }

  insert(record) {
    const pid = record.id;
    if (this.byId.has(pid)) {
      return false;
    }
    this.byId.set(pid, record);
    this.order.push(pid);
    this.sortIds();
    return true;
  }

  remove(pid) {
    if (!this.byId.has(pid)) {
      return null;
    }
    const record = this.byId.get(pid);
    this.byId.delete(pid);
    let index = 0;
    while (index < this.order.length) {
      if (this.order[index] === pid) {
        this.order.splice(index, 1);
        break;
      }
      index += 1;
    }
    return record;
  }

  sortIds() {
    const ids = this.order;
    let i = 1;
    while (i < ids.length) {
      const key = ids[i];
      let j = i - 1;
      while (j >= 0 && ids[j] > key) {
        ids[j + 1] = ids[j];
        j -= 1;
      }
      ids[j + 1] = key;
      i += 1;
    }
    return ids;
  }

  ids() {
    return this.order.slice();
  }

  records() {
    const out = [];
    for (const pid of this.order) {
      out.push(this.byId.get(pid));
    }
    return out;
  }

  filterPlan(plan) {
    const picked = [];
    for (const record of this.records()) {
      if (plan === "*" || record.plan === plan) {
        picked.push(record);
      }
    }
    return picked;
  }
}

function fieldValue(record, field) {
  if (field === "score") {
    return scoreOf(record);
  }
  return record[field];
}

function planKnown(plan) {
  return plan === "*" || validPlan(plan);
}

module.exports = {
  LOW_AGE, HIGH_AGE, LOW_BP, HIGH_BP, TIER_CUTS,
  makePatient, scoreOf, tierOf, Store, fieldValue, planKnown,
};
