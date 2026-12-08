"use strict";

const { statusFor } = require("./domain");

function calculate(racers) {
  const values = racers.map((racer) => racer.points).sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return { count: 0, meanX10: 0, median: 0, p90: 0, outliers: 0, top: "none" };
  }
  const total = values.reduce((sum, value) => sum + value, 0);
  const meanX10 = Math.floor((total * 10) / count);
  const median = values[Math.floor((count - 1) / 2)];
  const p90Index = Math.floor((9 * count + 9) / 10) - 1;
  const p90 = values[Math.max(0, Math.min(count - 1, p90Index))];
  const outliers = values.filter((value) => value * count > 2 * total).length;
  let leader = null;
  for (const racer of racers) {
    if (leader === null || racer.points > leader.points ||
        (racer.points === leader.points && racer.id < leader.id)) {
      leader = racer;
    }
  }
  return { count, meanX10, median, p90, outliers, top: leader.id };
}

function renderRow(racer) {
  return `ROW id=${racer.id} car=${racer.car} speed=${racer.speed} grip=${racer.grip} ` +
    `runs=${racer.runs} points=${racer.points} best=${racer.best} status=${statusFor(racer.points)}`;
}

function renderReport(summary, totalRuns, totalPoints) {
  return [
    `RACERS ${summary.count}`,
    `RUNS ${totalRuns}`,
    `POINTS ${totalPoints}`,
    `MEAN_X10 ${summary.meanX10}`,
    `MEDIAN ${summary.median}`,
    `P90 ${summary.p90}`,
    `OUTLIERS ${summary.outliers}`,
    `TOP ${summary.top}`,
    "END",
  ];
}

module.exports = { calculate, renderRow, renderReport };
