"use strict";

const { createUnit } = require("./domain");

function createRegistry() {
  const units = new Map();

  function clear() {
    units.clear();
  }

  function add(unit) {
    if (units.has(unit.uid) || units.size >= 64) {
      return false;
    }
    units.set(unit.uid, unit);
    return true;
  }

  function get(uid) {
    return units.has(uid) ? units.get(uid) : null;
  }

  function ordered() {
    return Array.from(units.keys()).sort().map((uid) => units.get(uid));
  }

  function occupied(r, c, ignore = null) {
    for (const unit of units.values()) {
      if (unit.uid !== ignore && unit.r === r && unit.c === c) {
        return true;
      }
    }
    return false;
  }

  function snapshot() {
    // Detach every mutable unit field from live objects.
    return ordered().map((unit) => ({
      uid: unit.uid,
      team: unit.team,
      r: unit.r,
      c: unit.c,
      power: unit.power,
      cost: unit.cost,
      moves: unit.moves,
      claimed: unit.claimed,
    }));
  }

  function restore(rows) {
    units.clear();
    for (const row of rows) {
      const unit = createUnit(row.uid, row.team, row.r, row.c,
        row.power, row.cost, row.moves, row.claimed);
      units.set(unit.uid, unit);
    }
  }

  function teamCount(team) {
    let total = 0;
    for (const unit of units.values()) {
      if (unit.team === team) {
        total += 1;
      }
    }
    return total;
  }

  return {
    units,
    clear,
    add,
    get,
    ordered,
    occupied,
    snapshot,
    restore,
    teamCount,
    get size() { return units.size; },
  };
}

module.exports = { createRegistry };
