"use strict";

const { floorDiv } = require("./domain");

function evaluateMetrics(values, target) {
  const count = values.length;
  if (count === 0) {
    return {
      count: 0, sum: 0, min: 0, max: 0, mean: 0,
      median: 0, p25: 0, p75: 0, outliers: 0, match: 0,
    };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const mean = floorDiv(total, count);
  const median = count % 2 === 1
    ? ordered[Math.floor(count / 2)]
    : floorDiv(ordered[Math.floor(count / 2) - 1] + ordered[Math.floor(count / 2)], 2);
  const p25 = ordered[Math.floor(((count - 1) * 25) / 100)];
  const p75 = ordered[Math.floor(((count - 1) * 75) / 100)];
  const iqr = p75 - p25;
  const lowFence = p25 - 2 * iqr;
  const highFence = p75 + 2 * iqr;
  let outliers = 0;
  let matched = 0;
  for (const value of ordered) {
    if (value < lowFence || value > highFence) {
      outliers += 1;
    }
    if (value === target) {
      matched += 1;
    }
  }
  return {
    count, sum: total, min: ordered[0], max: ordered[count - 1],
    mean, median, p25, p75, outliers, match: matched,
  };
}

function renderEntry(entry) {
  return `ENTRY id=${entry.ident} value=${entry.value}`;
}

function renderFilter(count, sum, top) {
  return `OK FILTER count=${count} sum=${sum} top=${top}`;
}

function renderReport(stats, target, passes, revision, alert) {
  const flag = alert ? "yes" : "no";
  return `OK REPORT count=${stats.count} sum=${stats.sum} min=${stats.min} `
    + `max=${stats.max} mean=${stats.mean} median=${stats.median} `
    + `p25=${stats.p25} p75=${stats.p75} outliers=${stats.outliers} `
    + `match=${stats.match} target=${target} pass=${passes} revision=${revision} alert=${flag}`;
}

module.exports = { evaluateMetrics, renderEntry, renderFilter, renderReport };
