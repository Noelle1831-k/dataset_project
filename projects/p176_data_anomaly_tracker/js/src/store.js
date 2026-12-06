"use strict";

const MAX_SERIES = 100;
const MAX_POINTS = 2000;
const MAX_SNAPSHOTS = 50;

function newState() {
  return { series: {}, anomalies: [], snapshots: [], nextAnomaly: 1 };
}

function newSeries(id, window, thresholdBp) {
  return { id: id, window: window, thresholdBp: thresholdBp, points: [] };
}

function findPoint(points, timestamp) {
  for (let i = 0; i < points.length; i += 1) {
    if (points[i].ts === timestamp) {
      return i;
    }
  }
  return -1;
}

function insertPoint(points, point) {
  let pos = 0;
  while (pos < points.length && points[pos].ts < point.ts) {
    pos += 1;
  }
  if (pos < points.length && points[pos].ts === point.ts) {
    points[pos].value = point.value;
    return false;
  }
  points.splice(pos, 0, point);
  return true;
}

function findAnomaly(state, anomalyId) {
  for (let i = 0; i < state.anomalies.length; i += 1) {
    if (state.anomalies[i].aid === anomalyId) {
      return state.anomalies[i];
    }
  }
  return null;
}

function findAnomalyAt(state, seriesId, timestamp) {
  for (let i = 0; i < state.anomalies.length; i += 1) {
    const anomaly = state.anomalies[i];
    if (anomaly.sid === seriesId && anomaly.ts === timestamp) {
      return anomaly;
    }
  }
  return null;
}

module.exports = {
  MAX_SERIES, MAX_POINTS, MAX_SNAPSHOTS,
  newState, newSeries, findPoint, insertPoint, findAnomaly, findAnomalyAt,
};
