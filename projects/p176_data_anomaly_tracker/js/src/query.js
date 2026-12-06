"use strict";

const analytics = require("./analytics");

function selectPoints(series, low, high) {
  const chosen = [];
  for (let i = 0; i < series.points.length; i += 1) {
    const point = series.points[i];
    if (point.ts < low) {
      continue;
    }
    if (point.ts > high) {
      break;
    }
    chosen.push(point);
  }
  return chosen;
}

function countAlerts(state, seriesId, low, high) {
  let count = 0;
  for (let i = 0; i < state.anomalies.length; i += 1) {
    const anomaly = state.anomalies[i];
    if (anomaly.sid === seriesId && anomaly.ts >= low && anomaly.ts <= high) {
      count += 1;
    }
  }
  return count;
}

function queryRange(state, series, low, high) {
  const stats = analytics.rangeSummary(selectPoints(series, low, high));
  const alerts = countAlerts(state, series.id, low, high);
  return `OK QUERY ${series.id} n=${stats.count} min=${stats.min} max=${stats.max} mean=${stats.mean} anomalies=${alerts}`;
}

module.exports = { selectPoints, countAlerts, queryRange };
