"use strict";

const LIMIT = 50;

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function snapshot(state) {
  if (state.snapshots.length >= LIMIT) {
    state.snapshots.shift();
  }
  state.snapshots.push({
    series: clone(state.series),
    anomalies: clone(state.anomalies),
    nextAnomaly: state.nextAnomaly,
  });
}

function undo(state) {
  if (state.snapshots.length === 0) {
    return "ERR STATE";
  }
  const saved = state.snapshots.pop();
  state.series = saved.series;
  state.anomalies = saved.anomalies;
  state.nextAnomaly = saved.nextAnomaly;
  return "OK UNDO";
}

function depth(state) {
  let count = 0;
  for (let i = 0; i < state.snapshots.length; i += 1) {
    count += 1;
  }
  return count;
}

module.exports = { snapshot, undo, depth };
