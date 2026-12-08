"use strict";

const { coverageBps, compareIds } = require("./domain");

function median(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) {
    return 0;
  }
  const left = sortedValues[Math.floor((count - 1) / 2)];
  const right = sortedValues[Math.floor(count / 2)];
  return Math.floor((left + right) / 2);
}

function percentile(sortedValues, percent) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const raw = Math.floor((sortedValues.length * percent + 99) / 100) - 1;
  const index = Math.max(0, Math.min(raw, sortedValues.length - 1));
  return sortedValues[index];
}

function bestUnit(units) {
  return units.reduce((best, unit) => {
    if (best === null || unit.bps > best.bps) {
      return unit;
    }
    if (unit.bps === best.bps && compareIds(unit, best) < 0) {
      return unit;
    }
    return best;
  }, null);
}

function worstUnit(units) {
  return units.reduce((worst, unit) => {
    if (worst === null || unit.bps < worst.bps) {
      return unit;
    }
    if (unit.bps === worst.bps && compareIds(unit, worst) < 0) {
      return unit;
    }
    return worst;
  }, null);
}

function summarize(units) {
  if (units.length === 0) {
    return null;
  }
  const values = units.map((unit) => unit.bps).sort((left, right) => left - right);
  const total = units.reduce((sum, unit) => sum + unit.total, 0);
  const covered = units.reduce((sum, unit) => sum + unit.covered, 0);
  const gaps = units.filter((unit) => unit.status === "GAP").length;
  return {
    count: units.length,
    gaps,
    total,
    covered,
    overall: coverageBps(total, covered),
    mean: Math.floor(values.reduce((sum, value) => sum + value, 0) / values.length),
    median: median(values),
    p90: percentile(values, 90),
    best: bestUnit(units),
    worst: worstUnit(units),
  };
}

function buildReport(units) {
  const data = summarize(units);
  if (data === null) {
    return ["REPORT count=0 gaps=0", "EMPTY"];
  }
  return [
    `REPORT count=${data.count} gaps=${data.gaps}`,
    `TOTAL lines=${data.total} covered=${data.covered} bps=${data.overall}`,
    `MEAN bps=${data.mean} MEDIAN bps=${data.median} P90 bps=${data.p90}`,
    `BEST id=${data.best.id} bps=${data.best.bps}`,
    `WORST id=${data.worst.id} bps=${data.worst.bps}`,
  ];
}

module.exports = { median, percentile, summarize, buildReport };
