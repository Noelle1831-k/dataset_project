"use strict";

// Aggregate statistics over all registered drivers.

function compareDrivers(a, b) {
  if (a.best_total !== b.best_total) {
    return a.best_total - b.best_total;
  }
  if (a.id !== b.id) {
    return a.id < b.id ? -1 : 1;
  }
  return 0;
}

function doStats(garage, tokens) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  let runs = 0;
  let boost = 0;
  const completed = [];
  for (const drv of garage.drivers) {
    runs += drv.runs;
    boost += drv.boost;
    if (drv.runs > 0 && drv.best_total >= 0) {
      completed.push(drv);
    }
  }
  completed.sort(compareDrivers);
  let totalMs = 0;
  for (const drv of completed) {
    totalMs += drv.best_total;
  }
  let mean = 0;
  let median = 0;
  let fastest = "-";
  let fastestLap = 0;
  if (completed.length > 0) {
    const count = completed.length;
    mean = Math.floor(totalMs / count);
    const mid = Math.floor(count / 2);
    if (count % 2 === 1) {
      median = completed[mid].best_total;
    } else {
      median = Math.floor((completed[mid - 1].best_total + completed[mid].best_total) / 2);
    }
    fastest = completed[0].id;
    fastestLap = completed[0].best_lap;
    for (const drv of completed) {
      if (drv.best_lap >= 0 && drv.best_lap < fastestLap) {
        fastestLap = drv.best_lap;
      }
    }
  }
  return `STATS drivers=${garage.drivers.length} completed=${completed.length} ` +
    `runs=${runs} mean=${mean} median=${median} fastest=${fastest} ` +
    `fastest_lap=${fastestLap} boost=${boost}`;
}

module.exports = { doStats, compareDrivers };
