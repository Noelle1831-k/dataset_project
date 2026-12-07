"use strict";

const { GRADES } = require("./domain");
const { topEntries } = require("./search");

function percentile90(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[Math.max(0, index)];
}

function evaluateMetrics(entries) {
  const scores = entries.map((entry) => entry.strength);
  const totalScore = scores.reduce((sum, score) => sum + score, 0);
  const count = scores.length;
  const vaults = new Set(entries.map((entry) => entry.vault)).size;
  const mean = count === 0 ? 0 : Math.floor(totalScore / count);
  const ordered = scores.slice().sort((left, right) => left - right);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else if (count > 0) {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  const stats = {
    total: count,
    vaults,
    mean,
    median,
    p90: percentile90(scores),
  };
  GRADES.forEach((grade) => {
    stats[grade.toLowerCase()] = 0;
  });
  entries.forEach((entry) => {
    stats[entry.grade.toLowerCase()] += 1;
  });
  return stats;
}

function renderReport(entries, topCount) {
  const stats = evaluateMetrics(entries);
  const header = `REPORT total=${stats.total} vaults=${stats.vaults} mean=${stats.mean} `
    + `median=${stats.median} p90=${stats.p90} strong=${stats.strong} `
    + `good=${stats.good} fair=${stats.fair} weak=${stats.weak} critical=${stats.critical}`;
  const lines = [header];
  const ranked = topEntries(entries, topCount);
  if (ranked.length === 0) {
    lines.push("TOP NONE");
  } else {
    ranked.forEach((entry) => {
      lines.push(`TOP id=${entry.ident} strength=${entry.strength} grade=${entry.grade}`);
    });
  }
  return lines;
}

module.exports = { evaluateMetrics, renderReport };
