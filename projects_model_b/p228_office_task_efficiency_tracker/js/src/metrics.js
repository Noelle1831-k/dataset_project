"use strict";

// Statistical rollups, percentile helpers and output renderers.

const { CATEGORIES, STATUS_DONE, categoryOf, taskScore } = require("./domain");
const { ParseError, rejectUnknown } = require("./lexer");
const { fail } = require("./ops");

function formatTask(task) {
  return `TASK id=${task.tid} cat=${task.cat} status=${task.status}`
    + ` est=${task.est} spent=${task.spent} due=${task.due}`
    + ` done_at=${task.doneAt} score=${taskScoreOf(task)}`;
}

function taskScoreOf(task) {
  return taskScore(task);
}

function meanOf(values) {
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianOf(sortedValues) {
  const size = sortedValues.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) return sortedValues[mid];
  return Math.floor((sortedValues[mid - 1] + sortedValues[mid]) / 2);
}

function percentileOf(sortedValues, percent) {
  const index = Math.floor(((sortedValues.length - 1) * percent) / 100);
  return sortedValues[index];
}

function utilizationBps(planned, spent) {
  if (spent <= 0) return 0;
  return Math.floor((planned * 10000) / spent);
}

function runReport(registry, fields) {
  rejectUnknown(fields, ["cat"]);
  let wantCat = null;
  if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
    wantCat = categoryOf(fields.cat);
    if (wantCat === null) throw new ParseError("ARG");
  }
  const done = registry.all().filter((task) => (
    task.status === STATUS_DONE && (wantCat === null || task.cat === wantCat)
  ));
  if (done.length === 0) return fail("EMPTY");
  const scores = done.map(taskScoreOf).sort((a, b) => a - b);
  let totalEst = 0;
  let totalSpent = 0;
  let totalWeighted = 0;
  let ontime = 0;
  for (const task of done) {
    totalEst += task.est;
    totalSpent += task.spent;
    totalWeighted += task.weighted;
    if (task.doneAt <= task.due) ontime += 1;
  }
  const lines = [`REPORT n=${done.length} mean=${meanOf(scores)}`
    + ` median=${medianOf(scores)} p90=${percentileOf(scores, 90)}`
    + ` best=${scores[scores.length - 1]} worst=${scores[0]}`
    + ` util=${utilizationBps(totalEst, totalSpent)} ontime=${ontime}`
    + ` focus=${Math.floor(totalWeighted / Math.max(1, totalSpent))}`];
  for (const name of CATEGORIES) {
    if (wantCat !== null && name !== wantCat) continue;
    const rows = done.filter((task) => task.cat === name);
    if (rows.length === 0) continue;
    const catScores = rows.map(taskScoreOf).sort((a, b) => a - b);
    let catEst = 0;
    let catSpent = 0;
    for (const task of rows) {
      catEst += task.est;
      catSpent += task.spent;
    }
    lines.push(`CAT cat=${name} n=${rows.length} mean=${meanOf(catScores)}`
      + ` util=${utilizationBps(catEst, catSpent)}`);
  }
  return { ok: true, lines };
}

module.exports = {
  formatTask,
  meanOf,
  medianOf,
  percentileOf,
  utilizationBps,
  runReport,
};
