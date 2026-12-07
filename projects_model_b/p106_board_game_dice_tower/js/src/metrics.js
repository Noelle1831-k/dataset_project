"use strict";

function computeStats(rolls) {
  const stats = {
    count: 0,
    sum: 0,
    meanBp: 0,
    median: 0,
    max: 0,
    perfect: 0,
  };
  if (rolls.length === 0) {
    return stats;
  }
  const totals = [];
  let total = 0;
  let maximum = 0;
  let perfect = 0;
  for (const roll of rolls) {
    totals.push(roll.total);
    total += roll.total;
    if (roll.total > maximum) {
      maximum = roll.total;
    }
    if (roll.perfect) {
      perfect += 1;
    }
  }
  totals.sort((left, right) => left - right);
  const count = totals.length;
  stats.count = count;
  stats.sum = total;
  stats.meanBp = Math.floor(total * 10000 / count);
  stats.median = medianOf(totals);
  stats.max = maximum;
  stats.perfect = perfect;
  return stats;
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function statsLine(stats) {
  return `STATS rolls=${stats.count} sum=${stats.sum} mean_bp=${stats.meanBp} `
    + `median=${stats.median} max=${stats.max} perfect=${stats.perfect}`;
}

module.exports = { computeStats, medianOf, statsLine };
