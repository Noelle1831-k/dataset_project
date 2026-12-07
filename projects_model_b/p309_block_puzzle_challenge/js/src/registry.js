"use strict";

const { makeRun } = require("./domain");

function createRegistry() {
  const runs = new Map();
  let activeId = null;
  let nextId = 1;

  function create(level, target) {
    const run = makeRun(nextId, level, target);
    nextId += 1;
    runs.set(run.id, run);
    activeId = run.id;
    return run;
  }

  function get(id) {
    const run = runs.get(id);
    return run === undefined ? null : run;
  }

  function active() {
    if (activeId === null) return null;
    const run = runs.get(activeId);
    return run === undefined ? null : run;
  }

  function abandonActive() {
    const run = active();
    if (run !== null && run.status === "active") {
      run.status = "abandoned";
      return run.id;
    }
    return null;
  }

  function ordered() {
    return Array.from(runs.values()).sort((left, right) => left.id - right.id);
  }

  function total() {
    return runs.size;
  }

  function statusCount(status) {
    let count = 0;
    for (const run of runs.values()) {
      if (run.status === status) count += 1;
    }
    return count;
  }

  return { create, get, active, abandonActive, ordered, total, statusCount };
}

module.exports = { createRegistry };
