"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function truncDiv(num, den) {
  if (den === 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(num) / Math.abs(den));
  return num < 0 ? -magnitude : magnitude;
}

function createSeries(state, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const id = parts[1];
  const window = parser.parseInteger(parts[2]);
  const threshold = parser.parseInteger(parts[3]);
  if (!parser.validId(id) || window === null || threshold === null) {
    return "ERR ARG";
  }
  if (window < 2 || window > 50 || threshold < 0 || threshold > 100000) {
    return "ERR RANGE";
  }
  history.snapshot(state);
  if (Object.prototype.hasOwnProperty.call(state.series, id)) {
    state.series[id].window = window;
    state.series[id].thresholdBp = threshold;
  } else {
    if (Object.keys(state.series).length >= store.MAX_SERIES) {
      state.snapshots.pop();
      return "ERR FULL";
    }
    state.series[id] = store.newSeries(id, window, threshold);
  }
  return "OK SERIES " + id;
}

function deleteSeries(state, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const id = parts[1];
  if (!Object.prototype.hasOwnProperty.call(state.series, id)) {
    return "ERR NOT_FOUND";
  }
  history.snapshot(state);
  delete state.series[id];
  const kept = [];
  for (let i = 0; i < state.anomalies.length; i += 1) {
    if (state.anomalies[i].sid !== id) {
      kept.push(state.anomalies[i]);
    }
  }
  state.anomalies = kept;
  return "OK DELETE " + id;
}

function observe(state, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const id = parts[1];
  const timestamp = parser.parseInteger(parts[2]);
  const value = parser.parseInteger(parts[3]);
  if (timestamp === null || value === null) {
    return "ERR ARG";
  }
  if (timestamp < 0 || timestamp > 1000000000 || Math.abs(value) > 1000000) {
    return "ERR RANGE";
  }
  if (!Object.prototype.hasOwnProperty.call(state.series, id)) {
    return "ERR NOT_FOUND";
  }
  const series = state.series[id];
  const index = store.findPoint(series.points, timestamp);
  if (index < 0 && series.points.length >= store.MAX_POINTS) {
    return "ERR FULL";
  }
  history.snapshot(state);
  if (index >= 0) {
    series.points[index].value = value;
  } else {
    store.insertPoint(series.points, { ts: timestamp, value: value });
  }
  return `OK OBSERVE ${id} ${timestamp}`;
}

function analyze(state, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const id = parts[1];
  if (!Object.prototype.hasOwnProperty.call(state.series, id)) {
    return "ERR NOT_FOUND";
  }
  const series = state.series[id];
  if (series.points.length < 2) {
    return "ERR STATE";
  }
  const count = Math.min(series.window, series.points.length);
  const windowPoints = series.points.slice(series.points.length - count);
  let total = 0;
  for (let i = 0; i < windowPoints.length; i += 1) {
    total += windowPoints[i].value;
  }
  const mean = truncDiv(total, count);
  let mad = 0;
  for (let i = 0; i < windowPoints.length; i += 1) {
    mad += Math.abs(windowPoints[i].value - mean);
  }
  mad = Math.floor(mad / count);
  const latest = windowPoints[count - 1];
  const deviation = Math.abs(latest.value - mean);
  const existing = store.findAnomalyAt(state, id, latest.ts);
  if (existing !== null) {
    return `ANOMALY ${existing.aid} ${id} ${latest.ts} ${latest.value} ${existing.score}`;
  }
  const anomalous = (mad === 0 && deviation > 0) ||
    (mad > 0 && deviation * 10000 > series.thresholdBp * mad);
  if (!anomalous) {
    return `OK ANALYZE ${id} normal`;
  }
  history.snapshot(state);
  let score = deviation * 10000;
  if (mad > 0) {
    score = Math.floor(score / mad);
  }
  const anomaly = {
    aid: "A" + state.nextAnomaly, sid: id, ts: latest.ts,
    value: latest.value, score: score, acked: false,
  };
  state.nextAnomaly += 1;
  state.anomalies.push(anomaly);
  return `ANOMALY ${anomaly.aid} ${id} ${anomaly.ts} ${anomaly.value} ${score}`;
}

function acknowledge(state, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const anomaly = store.findAnomaly(state, parts[1]);
  if (anomaly === null) {
    return "ERR NOT_FOUND";
  }
  if (anomaly.acked) {
    return "ERR EXISTS";
  }
  history.snapshot(state);
  anomaly.acked = true;
  return "OK ACK " + anomaly.aid;
}

module.exports = { createSeries, deleteSeries, observe, analyze, acknowledge, truncDiv };
