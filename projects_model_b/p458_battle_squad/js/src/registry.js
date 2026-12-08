"use strict";

const { withStats } = require("./domain");

const MAX_UNITS = 512;

function createRegistry() {
  const units = [];

  function findIndex(uid) {
    for (let pos = 0; pos < units.length; pos += 1) {
      if (units[pos].id === uid) {
        return pos;
      }
    }
    return -1;
  }

  function find(uid) {
    const pos = findIndex(uid);
    return pos < 0 ? undefined : units[pos];
  }

  function add(unit) {
    if (units.length >= MAX_UNITS || find(unit.id) !== undefined) {
      return false;
    }
    units.push(unit);
    return true;
  }

  function remove(uid) {
    const pos = findIndex(uid);
    if (pos < 0) {
      return undefined;
    }
    return units.splice(pos, 1)[0];
  }

  function update(uid, power, stamina, cost) {
    const pos = findIndex(uid);
    if (pos < 0) {
      return undefined;
    }
    units[pos] = withStats(units[pos], power, stamina, cost);
    return units[pos];
  }

  function count() {
    return units.length;
  }

  function activeCount() {
    let total = 0;
    for (const unit of units) {
      if (unit.active === 1) {
        total += 1;
      }
    }
    return total;
  }

  function totalPower() {
    let total = 0;
    for (const unit of units) {
      total += unit.power;
    }
    return total;
  }

  return { units, findIndex, find, add, remove, update, count, activeCount, totalPower };
}

module.exports = { MAX_UNITS, createRegistry };
