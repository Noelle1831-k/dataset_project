"use strict";

const domain = require("./domain");

function createRegistry() {
  const runs = new Map();

  function contains(driver) {
    return runs.has(driver);
  }

  function resolveRun(driver) {
    const run = runs.get(driver);
    return run === undefined ? null : run;
  }

  function put(run) {
    runs.set(run.driver, run);
  }

  function drop(driver) {
    const run = resolveRun(driver);
    runs.delete(driver);
    return run;
  }

  function allRuns() {
    return Array.from(runs.keys()).sort().map((key) => runs.get(key));
  }

  function count() {
    return runs.size;
  }

  function snapshot() {
    return allRuns().map((run) => domain.cloneRun(run));
  }

  function restore(records) {
    runs.clear();
    for (const record of records) {
      const run = domain.cloneRun(record);
      runs.set(run.driver, run);
    }
  }

  return { contains, resolveRun, put, drop, allRuns, count, snapshot, restore };
}

module.exports = { createRegistry };
