"use strict";

const { createRun, ACTIVE, ESCAPED, EXHAUSTED } = require("./domain");

function createRegistry() {
  const runs = new Map();
  let nextId = 1;

  function create(level, budget) {
    const run = createRun(nextId, level, budget);
    runs.set(run.runId, run);
    nextId += 1;
    return run;
  }

  function get(runId) {
    return runs.get(runId);
  }

  function allRuns() {
    return Array.from(runs.keys())
      .sort((left, right) => left - right)
      .map((runId) => runs.get(runId));
  }

  function count() {
    return runs.size;
  }

  function statusCounts() {
    const counters = { [ACTIVE]: 0, [ESCAPED]: 0, [EXHAUSTED]: 0 };
    for (const run of runs.values()) {
      counters[run.status] += 1;
    }
    return counters;
  }

  function lookupMany(runIds) {
    return runIds.map((runId) => runs.get(runId)).filter((run) => run !== undefined);
  }

  return { create, get, allRuns, count, statusCounts, lookupMany };
}

module.exports = { createRegistry };
