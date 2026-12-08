"use strict";

const { newRun } = require("./domain");

function createRegistry() {
  // Closure-held repository: one live run plus finalized clear records.
  const state = {
    nextRun: 1,
    current: null,
    records: [],
    levels: new Map(),
    starts: 0,
    abandoned: 0,
    clears: 0,
    traps: 0,
  };

  function start(level, abandoned) {
    state.levels.set(level.levelId, level);
    if (abandoned && state.current !== null) {
      state.abandoned += 1;
    }
    state.starts += 1;
    state.current = newRun(level, state.nextRun);
    state.nextRun += 1;
    return state.current;
  }

  function current() {
    return state.current;
  }

  function level(levelId) {
    return state.levels.get(levelId) || null;
  }

  function finalize(run, score) {
    // Clearing and trapping are recorded exactly once per run attempt.
    if (run.finalized) {
      return;
    }
    run.finalized = true;
    if (run.status === "CLEARED") {
      state.records.push({
        run: run.runId,
        id: run.level.levelId,
        score,
        ticks: run.ticks,
        moves: run.moves,
        stars: run.collected.size,
      });
      state.clears += 1;
    } else if (run.status === "TRAPPED") {
      state.traps += 1;
    }
  }

  function revoke(runId) {
    const before = state.records.length;
    state.records = state.records.filter((row) => row.run !== runId);
    if (state.records.length < before) {
      state.clears = Math.max(0, state.clears - 1);
    }
  }

  function records() {
    return state.records.slice();
  }

  function recordCount() {
    return state.records.length;
  }

  function counters() {
    return {
      starts: state.starts,
      abandoned: state.abandoned,
      clears: state.clears,
      traps: state.traps,
    };
  }

  return { start, current, level, finalize, revoke, records, recordCount, counters };
}

module.exports = { createRegistry };
