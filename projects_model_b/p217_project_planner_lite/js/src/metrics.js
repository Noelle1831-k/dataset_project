"use strict";

const { DONE, truncDiv, scoreOf } = require("./domain");
const { summarize } = require("./registry");

function meanOf(values) {
  return truncDiv(values.reduce((acc, value) => acc + value, 0), values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return truncDiv(values[mid - 1] + values[mid], 2);
}

function percentileOf(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const idx = Math.floor((pct * (values.length - 1)) / 100);
  return values[idx];
}

function scoreSummary(tasks) {
  const values = tasks.map((task) => scoreOf(task));
  values.sort((left, right) => left - right);
  return {
    values,
    mean: meanOf(values),
    median: medianOf(values),
    p90: percentileOf(values, 90),
    min: values.length > 0 ? values[0] : 0,
    max: values.length > 0 ? values[values.length - 1] : 0,
  };
}

function reportLines(registry, tick) {
  const snap = summarize(registry);
  const counts = snap.counts;
  const effort = snap.effort;
  const stats = scoreSummary(snap.tasks);
  let late = 0;
  for (const task of snap.tasks) {
    if (task.due <= tick && task.status !== DONE) {
      late += 1;
    }
  }
  const head = "REPORT tick=" + tick + " total=" + snap.total + " todo=" + counts.TODO +
    " doing=" + counts.DOING + " done=" + counts.DONE + " blocked=" + counts.BLOCKED;
  const load = "EFFORT todo=" + effort.TODO + " doing=" + effort.DOING +
    " done=" + effort.DONE + " blocked=" + effort.BLOCKED;
  const score = "SCORE mean=" + stats.mean + " median=" + stats.median +
    " p90=" + stats.p90 + " max=" + stats.max + " min=" + stats.min;
  return [head, load, score, "LATE n=" + late];
}

module.exports = { meanOf, medianOf, percentileOf, scoreSummary, reportLines };
