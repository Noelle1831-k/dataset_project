"use strict";

const { InputError, decodeUid } = require("./lexer");

function lowerMedian(ordered) {
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function createMetricsEngine() {
  function summarize(user) {
    if (user.entries.length === 0) {
      throw new InputError("EMPTY", user.uid);
    }
    const loads = user.entries.map((entry) => entry[3]);
    loads.sort((left, right) => left - right);
    let total = 0;
    const muscles = new Map();
    for (const entry of user.entries) {
      total += entry[3];
      const muscle = entry[4];
      muscles.set(muscle, (muscles.get(muscle) || 0) + entry[3]);
    }
    const count = loads.length;
    const p90Index = Math.floor(((count - 1) * 9) / 10);
    let topMuscle = "";
    let topLoad = -1;
    for (const [name, value] of muscles.entries()) {
      if (value > topLoad || (value === topLoad && (topMuscle === "" || name < topMuscle))) {
        topMuscle = name;
        topLoad = value;
      }
    }
    return {
      sessions: count,
      total,
      mean: Math.floor(total / count),
      median: lowerMedian(loads),
      max: loads[loads.length - 1],
      p90: loads[p90Index],
      top: topMuscle,
    };
  }

  function report(registry, uidToken) {
    const uid = decodeUid(uidToken);
    const user = registry.get(uid);
    const stats = summarize(user);
    const line = "REPORT " + uid
      + " sessions=" + String(stats.sessions)
      + " total=" + String(stats.total)
      + " mean=" + String(stats.mean)
      + " median=" + String(stats.median)
      + " max=" + String(stats.max)
      + " p90=" + String(stats.p90)
      + " top=" + stats.top;
    return [line];
  }

  return { summarize, report };
}

module.exports = { createMetricsEngine };
