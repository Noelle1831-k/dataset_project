"use strict";

const { buildUnit, copyUnit, isLive, DESTROYED } = require("./domain");
const { MAX_UNITS } = require("./lexer");

function createRegistry() {
  const units = new Map();
  let registered = 0;
  let destroyed = 0;

  function add(unit) {
    if (units.has(unit.uid) || units.size >= MAX_UNITS) {
      return false;
    }
    units.set(unit.uid, unit);
    registered += 1;
    return true;
  }

  function get(uid) {
    return units.get(uid);
  }

  function noteDestroyed() {
    destroyed += 1;
  }

  function ordered() {
    return Array.from(units.keys())
      .sort()
      .map((key) => units.get(key));
  }

  function liveUnits() {
    return ordered().filter((unit) => isLive(unit));
  }

  function snapshot() {
    const clones = new Map();
    for (const [key, unit] of units) {
      clones.set(key, copyUnit(unit));
    }
    return { units: clones, registered: registered, destroyed: destroyed };
  }

  function restore(snap) {
    units.clear();
    for (const [key, unit] of snap.units) {
      units.set(key, copyUnit(unit));
    }
    registered = snap.registered;
    destroyed = snap.destroyed;
  }

  return {
    add, get, noteDestroyed, ordered, liveUnits, snapshot, restore,
    size: () => units.size,
    counters: () => ({ registered: registered, destroyed: destroyed }),
  };
}

module.exports = { createRegistry, DESTROYED, buildUnit };
