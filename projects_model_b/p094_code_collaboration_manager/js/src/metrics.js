"use strict";

const { STATUS_MERGED } = require("./domain");

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function computeScore(workspace) {
  const coverage = workspace.lines <= 0 ? 0 : Math.floor((workspace.reviewed * 10000) / workspace.lines);
  const base = Math.floor((coverage * 70) / 10000);
  let bonus = workspace.priority * 4;
  if (workspace.status === STATUS_MERGED) {
    bonus += 10;
  }
  const raw = base + bonus - workspace.conflicts * 6;
  return clamp(raw, 0, 100);
}

function meanScore(items) {
  let total = 0;
  for (const workspace of items) {
    total += computeScore(workspace);
  }
  if (items.length === 0) {
    return 0;
  }
  return Math.floor(total / items.length);
}

function medianLines(items) {
  if (items.length === 0) {
    return 0;
  }
  const ordered = items.map((workspace) => workspace.lines).sort((left, right) => left - right);
  const middle = Math.floor((ordered.length - 1) / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle] + ordered[middle + 1]) / 2);
}

function percentileScore(items, percent) {
  if (items.length === 0) {
    return 0;
  }
  const ordered = items.map((workspace) => computeScore(workspace)).sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function formatDetail(workspace) {
  return "DETAIL id=" + workspace.eid +
    " owner=" + workspace.owner +
    " lines=" + workspace.lines +
    " reviewed=" + workspace.reviewed +
    " coverage_bp=" + (workspace.lines <= 0 ? 0 : Math.floor((workspace.reviewed * 10000) / workspace.lines)) +
    " conflicts=" + workspace.conflicts +
    " priority=" + workspace.priority +
    " status=" + workspace.status +
    " rev=" + workspace.rev +
    " score=" + computeScore(workspace);
}

function formatResult(items) {
  return "RESULT count=" + items.length +
    " mean=" + meanScore(items) +
    " max=" + percentileScore(items, 100) +
    " p90=" + percentileScore(items, 90) +
    " median_lines=" + medianLines(items);
}

function formatRow(rank, workspace) {
  return "ROW rank=" + rank +
    " id=" + workspace.eid +
    " score=" + computeScore(workspace) +
    " lines=" + workspace.lines +
    " status=" + workspace.status;
}

module.exports = {
  clamp,
  computeScore,
  meanScore,
  medianLines,
  percentileScore,
  formatDetail,
  formatResult,
  formatRow,
};
