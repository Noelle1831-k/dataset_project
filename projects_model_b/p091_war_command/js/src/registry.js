"use strict";
// Indexed unit repository implemented as a module-scoped factory closure.

const { STATUSES } = require("./domain");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  let units = new Map();

  function clear() {
    units = new Map();
  }

  function add(unit) {
    if (units.has(unit.uid)) {
      return false;
    }
    units.set(unit.uid, unit);
    return true;
  }

  function get(uid) {
    return units.get(uid);
  }

  function remove(uid) {
    return units.delete(uid);
  }

  function all() {
    const values = Array.from(units.values());
    values.sort((left, right) => compareIds(left.uid, right.uid));
    return values;
  }

  function count() {
    return units.size;
  }

  function totalUpkeep() {
    let total = 0;
    for (const unit of units.values()) {
      total += unit.upkeep;
    }
    return total;
  }

  function totalPower() {
    let total = 0;
    for (const unit of units.values()) {
      total += unit.power;
    }
    return total;
  }

  function countStatus(status) {
    let total = 0;
    for (const unit of units.values()) {
      if (unit.status === status) {
        total += 1;
      }
    }
    return total;
  }

  function statusCounts() {
    const counts = {};
    for (const status of STATUSES) {
      counts[status] = countStatus(status);
    }
    return counts;
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, unit] of units.entries()) {
      copy.set(key, unit.copy());
    }
    return copy;
  }

  function restore(saved) {
    units = new Map();
    for (const [key, unit] of saved.entries()) {
      units.set(key, unit.copy());
    }
  }

  return {
    clear, add, get, remove, all, count, totalUpkeep, totalPower,
    countStatus, statusCounts, snapshot, restore,
  };
}

module.exports = { createRegistry, compareIds };
