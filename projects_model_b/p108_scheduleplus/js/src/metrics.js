"use strict";

const { STATUS_ACTIVE, STATUS_DONE, STATUS_PENDING, taskStatus } = require("./domain");

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  values.forEach((value) => {
    total += value;
  });
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90Of(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((ordered.length * 90) / 100);
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function countStatus(tasks, wanted) {
  return tasks.filter((task) => taskStatus(task) === wanted).length;
}

function evaluateMetrics(registry) {
  const tasks = registry.all();
  const totals = registry.totals();
  const pri = tasks.map((task) => task.pri);
  const dur = tasks.map((task) => task.dur);
  const durMean = meanOf(dur);
  const outliers = dur.filter((value) => value > durMean * 2).length;
  const rate = totals.span === 0 ? 0 : Math.floor((totals.planned * 10000) / totals.span);
  return [
    "REPORT count=" + tasks.length + " done=" + countStatus(tasks, STATUS_DONE) +
      " active=" + countStatus(tasks, STATUS_ACTIVE) +
      " pending=" + countStatus(tasks, STATUS_PENDING),
    "PRI mean=" + meanOf(pri) + " median=" + medianOf(pri) + " p90=" + p90Of(pri),
    "DUR mean=" + durMean + " median=" + medianOf(dur) + " p90=" + p90Of(dur) +
      " outliers=" + outliers,
    "UTIL planned=" + totals.planned + " span=" + totals.span + " rate=" + rate,
  ];
}

module.exports = { meanOf, medianOf, p90Of, countStatus, evaluateMetrics };
