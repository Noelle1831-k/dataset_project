"use strict";

const { SIDES, cloneUnit, isDown } = require("./domain");

function createRegistry() {
  let units = {};

  function reset() {
    units = {};
  }

  function add(unit) {
    if (Object.prototype.hasOwnProperty.call(units, unit.uid)) return false;
    units[unit.uid] = unit;
    return true;
  }

  function get(uid) {
    return Object.prototype.hasOwnProperty.call(units, uid) ? units[uid] : undefined;
  }

  function remove(uid) {
    if (!get(uid)) return false;
    delete units[uid];
    return true;
  }

  function all(side) {
    return Object.values(units)
      .filter((unit) => side === undefined || unit.side === side)
      .sort((left, right) => (left.uid < right.uid ? -1 : left.uid > right.uid ? 1 : 0));
  }

  function snapshot() {
    return Object.fromEntries(Object.entries(units).map(([uid, unit]) => [uid, cloneUnit(unit)]));
  }

  function restore(saved) {
    units = Object.fromEntries(Object.entries(saved).map(([uid, unit]) => [uid, cloneUnit(unit)]));
  }

  function count(side, activeOnly = false) {
    let rows = all(side);
    if (activeOnly) rows = rows.filter((unit) => !isDown(unit));
    return rows.length;
  }

  function activeBySide() {
    const counts = {};
    for (const side of SIDES) counts[side] = count(side, true);
    return counts;
  }

  return { reset, add, get, remove, all, snapshot, restore, count, activeBySide };
}

module.exports = { createRegistry };
