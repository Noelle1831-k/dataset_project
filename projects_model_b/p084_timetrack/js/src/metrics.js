"use strict";

const { canonicalRow } = require("./domain");

function computeReport(entries) {
  const values = entries.map((activity) => activity.minutes).sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return {
      count: 0, total: 0, mean: 0, median: 0, p90: 0, maximum: 0, minimum: 0,
    };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = Math.floor(total / count);
  let median = 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 0) {
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  } else {
    median = values[middle];
  }
  const p90Index = Math.floor((9 * count - 1) / 10);
  return {
    count,
    total,
    mean,
    median,
    p90: values[p90Index],
    maximum: values[count - 1],
    minimum: values[0],
  };
}

function renderReport(stats) {
  return `REPORT ${stats.count} ${stats.total} ${stats.mean} `
    + `${stats.median} ${stats.p90} ${stats.maximum} ${stats.minimum}`;
}

function renderQuery(matched, rows) {
  const lines = [`RESULT ${matched}`];
  for (const activity of rows) {
    lines.push(canonicalRow(activity));
  }
  return lines;
}

function renderBoard(allGroups, selected) {
  const lines = [`BOARD ${selected.length} ${allGroups.length}`];
  for (const row of selected) {
    lines.push(`CAT ${row[0]} ${row[1]} ${row[2]}`);
  }
  return lines;
}

module.exports = { computeReport, renderReport, renderQuery, renderBoard };
