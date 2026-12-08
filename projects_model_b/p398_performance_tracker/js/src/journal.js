"use strict";

const { METRICS } = require("./domain");

function createJournal() {
  const entries = new Map();
  let replayTotal = 0;

  function record(name, before, after) {
    if (!entries.has(name)) {
      entries.set(name, []);
    }
    const copyBefore = {};
    const copyAfter = {};
    for (const metric of METRICS) {
      copyBefore[metric] = before[metric];
      copyAfter[metric] = after[metric];
    }
    entries.get(name).push([copyBefore, copyAfter]);
  }

  function depth(name) {
    return entries.has(name) ? entries.get(name).length : 0;
  }

  function clear(name) {
    entries.delete(name);
  }

  function rollback(player, steps) {
    const history = entries.has(player.name) ? entries.get(player.name) : [];
    const actual = Math.min(steps, history.length);
    if (actual === 0) {
      return 0;
    }
    const base = history[history.length - actual][0];
    for (const metric of METRICS) {
      player.metrics[metric] = base[metric];
    }
    history.splice(history.length - actual, actual);
    replayTotal += actual;
    return actual;
  }

  function latestAfter(name) {
    const history = entries.has(name) ? entries.get(name) : [];
    if (history.length === 0) {
      return null;
    }
    return { ...history[history.length - 1][1] };
  }

  return { record, depth, clear, rollback, latestAfter, replayTotal: () => replayTotal };
}

module.exports = { createJournal };
