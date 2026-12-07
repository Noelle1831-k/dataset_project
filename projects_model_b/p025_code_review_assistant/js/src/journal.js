"use strict";

const { createRegistry, cloneRegistry } = require("./registry");

function createJournal() {
  const snapshots = new Map();
  snapshots.set(0, createRegistry());
  let revision = 0;
  function commit(registry) {
    if (revision >= 1000000) throw new Error("FULL");
    revision += 1;
    snapshots.set(revision, cloneRegistry(registry));
    return revision;
  }
  function isAvailable(target) { return snapshots.has(target) && target < revision; }
  function restore(target) {
    if (!isAvailable(target)) throw new Error("REVISION");
    return cloneRegistry(snapshots.get(target));
  }
  function currentState() { return cloneRegistry(snapshots.get(revision)); }
  return {
    commit, isAvailable, restore, currentState,
    get revision() { return revision; },
    get depth() { return snapshots.size; },
  };
}

module.exports = { createJournal };
