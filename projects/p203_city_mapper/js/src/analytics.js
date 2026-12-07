"use strict";

const { MODES } = require("./parser");

function modeStats(store, mode) {
  const legs = store.byMode(mode);
  const count = legs.length;
  let sumDist = 0;
  let sumDur = 0;
  for (const leg of legs) {
    sumDist += leg.dist;
    sumDur += leg.dur;
  }
  const meanDur = count > 0 ? Math.floor(sumDur / count) : 0;
  const durations = legs.map((leg) => leg.dur).sort((a, b) => a - b);
  const medianDur = count > 0 ? durations[Math.floor(count / 2)] : 0;
  return (
    "S " +
    MODES[mode] +
    " " +
    count +
    " " +
    sumDist +
    " " +
    sumDur +
    " " +
    meanDur +
    " " +
    medianDur
  );
}

function stats(store) {
  const lines = [];
  let totalCount = 0;
  let totalDist = 0;
  let totalDur = 0;
  for (let mode = 0; mode < MODES.length; mode += 1) {
    lines.push(modeStats(store, mode));
    for (const leg of store.byMode(mode)) {
      totalCount += 1;
      totalDist += leg.dist;
      totalDur += leg.dur;
    }
  }
  lines.push("TOTAL " + totalCount + " " + totalDist + " " + totalDur);
  return lines;
}

module.exports = { modeStats, stats };
