"use strict";

const { compareIds } = require("./domain");

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function createRegistry() {
  const units = new Map();

  function contains(uid) {
    return units.has(uid);
  }

  function get(uid) {
    const unit = units.get(uid);
    if (unit === undefined) {
      throw fail("NOT_FOUND");
    }
    return unit;
  }

  function add(unit) {
    if (units.has(unit.id)) {
      throw fail("DUP_ID");
    }
    units.set(unit.id, unit);
  }

  function replace(unit) {
    if (!units.has(unit.id)) {
      throw fail("NOT_FOUND");
    }
    units.set(unit.id, unit);
  }

  function remove(uid) {
    if (!units.has(uid)) {
      throw fail("NOT_FOUND");
    }
    units.delete(uid);
  }

  function list() {
    const result = Array.from(units.values());
    result.sort(compareIds);
    return result;
  }

  function size() {
    return units.size;
  }

  function totals() {
    let total = 0;
    let covered = 0;
    for (const unit of units.values()) {
      total += unit.total;
      covered += unit.covered;
    }
    return { total, covered };
  }

  function snapshot() {
    return new Map(units);
  }

  function restore(state) {
    units.clear();
    for (const [key, unit] of state) {
      units.set(key, unit);
    }
  }

  return { contains, get, add, replace, remove, list, size, totals, snapshot, restore };
}

module.exports = { createRegistry };
