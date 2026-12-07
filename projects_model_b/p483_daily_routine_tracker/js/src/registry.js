"use strict";

const { cloneRoutine } = require("./domain");

const MAX_ROUTINES = 64;

function createRegistry() {
  let routines = [];
  let byId = new Map();
  let version = 0;

  function find(id) {
    return byId.get(id) || null;
  }

  function contains(id) {
    return byId.has(id);
  }

  function add(routine) {
    routines.push(routine);
    byId.set(routine.id, routine);
  }

  function remove(id) {
    const routine = byId.get(id) || null;
    if (routine === null) return null;
    byId.delete(id);
    routines = routines.filter((item) => item.id !== id);
    return routine;
  }

  function bumpVersion() {
    version += 1;
    return version;
  }

  function count() {
    return routines.length;
  }

  function getVersion() {
    return version;
  }

  function snapshot() {
    return { version, routines: routines.map(cloneRoutine) };
  }

  function restore(snapshotValue) {
    version = snapshotValue.version;
    routines = snapshotValue.routines.map(cloneRoutine);
    byId = new Map();
    for (const routine of routines) byId.set(routine.id, routine);
  }

  function liveRoutines() {
    return routines;
  }

  return { find, contains, add, remove, bumpVersion, count, getVersion, snapshot,
    restore, liveRoutines, max: MAX_ROUTINES };
}

module.exports = { createRegistry };
