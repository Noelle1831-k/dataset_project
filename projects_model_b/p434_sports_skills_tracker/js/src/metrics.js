"use strict";

function masteryBp(record) {
  const target = Math.max(record.target, 1);
  const repPart = Math.floor((Math.min(record.reps, target) * 10000) / target);
  return record.best * 60 + Math.floor((repPart * 40) / 100);
}

function aggregate(values) {
  if (values.length === 0) return { mean: 0, median: 0, min: 0, max: 0 };
  let total = 0;
  for (const value of values) total += value;
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  let median = 0;
  if (size % 2 === 1) {
    median = ordered[Math.floor(size / 2)];
  } else {
    median = Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
  }
  return {
    mean: Math.floor(total / size),
    median,
    min: ordered[0],
    max: ordered[size - 1],
  };
}

function summaryLine(values) {
  const stats = aggregate(values);
  return "SUMMARY mean=" + String(stats.mean) + " median=" + String(stats.median) +
    " min=" + String(stats.min) + " max=" + String(stats.max);
}

function renderFilter(rows) {
  const lines = ["FILTER " + String(rows.length)];
  const values = [];
  for (const row of rows) {
    const score = masteryBp(row);
    values.push(score);
    lines.push("SKILL " + row.sid + " " + row.name + " " + row.sport + " " +
      String(row.level) + " " + String(score) + " " + String(row.reps));
  }
  lines.push(summaryLine(values));
  return lines;
}

function renderBoard(rows) {
  const lines = ["LEADERBOARD " + String(rows.length)];
  const values = [];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    const score = masteryBp(row);
    values.push(score);
    lines.push("RANK " + String(index + 1) + " " + row.sid + " " + String(score) + " " +
      String(row.best) + " " + String(row.reps));
  }
  lines.push(summaryLine(values));
  return lines;
}

module.exports = { masteryBp, aggregate, summaryLine, renderFilter, renderBoard };
