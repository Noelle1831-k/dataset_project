"use strict";

function truncate(num, den) {
  const magnitude = Math.floor(Math.abs(num) / Math.abs(den));
  return num < 0 ? -magnitude : magnitude;
}

function rangeSummary(points) {
  if (points.length === 0) {
    return { count: 0, min: "-", max: "-", mean: "-" };
  }
  let low = points[0].value;
  let high = points[0].value;
  let total = 0;
  for (let i = 0; i < points.length; i += 1) {
    const value = points[i].value;
    total += value;
    low = value < low ? value : low;
    high = value > high ? value : high;
  }
  return {
    count: points.length, min: String(low), max: String(high),
    mean: String(truncate(total, points.length)),
  };
}

function globalStats(state) {
  let points = 0;
  const keys = Object.keys(state.series);
  for (let i = 0; i < keys.length; i += 1) {
    points += state.series[keys[i]].points.length;
  }
  let unacked = 0;
  let score = 0;
  for (let i = 0; i < state.anomalies.length; i += 1) {
    const anomaly = state.anomalies[i];
    score += anomaly.score;
    if (!anomaly.acked) {
      unacked += 1;
    }
  }
  return `OK STATS series=${keys.length} points=${points} anomalies=${state.anomalies.length} unacked=${unacked} score=${score}`;
}

module.exports = { truncate, rangeSummary, globalStats };
