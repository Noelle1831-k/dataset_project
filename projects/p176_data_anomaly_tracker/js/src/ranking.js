"use strict";

const parser = require("./parser");

function metrics(state) {
  const rows = [];
  const keys = Object.keys(state.series);
  for (let i = 0; i < keys.length; i += 1) {
    const id = keys[i];
    let unacked = 0;
    let total = 0;
    let score = 0;
    for (let j = 0; j < state.anomalies.length; j += 1) {
      const anomaly = state.anomalies[j];
      if (anomaly.sid !== id) {
        continue;
      }
      total += 1;
      score += anomaly.score;
      if (!anomaly.acked) {
        unacked += 1;
      }
    }
    rows.push([id, unacked, total, score]);
  }
  return rows;
}

function compare(left, right) {
  if (left[1] !== right[1]) {
    return right[1] - left[1];
  }
  if (left[2] !== right[2]) {
    return right[2] - left[2];
  }
  if (left[3] !== right[3]) {
    return right[3] - left[3];
  }
  return left[0] < right[0] ? -1 : 1;
}

function rankSeries(state, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const limit = parser.parseInteger(parts[1]);
  if (limit === null) {
    return "ERR ARG";
  }
  if (limit < 1 || limit > 100) {
    return "ERR RANGE";
  }
  const rows = metrics(state);
  if (rows.length === 0) {
    return "OK RANK none";
  }
  rows.sort(compare);
  const lines = [];
  const count = Math.min(limit, rows.length);
  for (let i = 0; i < count; i += 1) {
    const row = rows[i];
    lines.push(`RANK ${row[0]} ${row[1]} ${row[2]} ${row[3]}`);
  }
  return lines.join("\n");
}

module.exports = { metrics, rankSeries };
