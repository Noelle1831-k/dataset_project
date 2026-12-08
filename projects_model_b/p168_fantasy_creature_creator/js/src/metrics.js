"use strict";

function evaluateMetrics(creatures, scoreFn) {
  const values = creatures.map((creature) => scoreFn(creature));
  values.sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, min: 0, max: 0, outliers: 0 };
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  let median = 0;
  if (count % 2 === 1) {
    median = values[middle];
  } else {
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  const p90 = values[Math.floor(((count - 1) * 90) / 100)];
  let dispersion = 0;
  for (const value of values) {
    dispersion += Math.abs(value - mean);
  }
  const averageDeviation = Math.floor(dispersion / count);
  let outliers = 0;
  if (averageDeviation > 0) {
    const threshold = 2 * averageDeviation;
    for (const value of values) {
      if (Math.abs(value - mean) > threshold) {
        outliers += 1;
      }
    }
  }
  return {
    count, mean, median, p90,
    min: values[0], max: values[count - 1], outliers,
  };
}

function speciesCounts(creatures) {
  const counts = {};
  for (const creature of creatures) {
    counts[creature.species] = (counts[creature.species] || 0) + 1;
  }
  return Object.keys(counts).sort().map((name) => [name, counts[name]]);
}

function renderStats(stats, counts) {
  const members = counts.map((pair) => `${pair[0]}=${pair[1]}`).join(",");
  return `STATS count=${stats.count} mean=${stats.mean} median=${stats.median} `
    + `p90=${stats.p90} min=${stats.min} max=${stats.max} `
    + `outliers=${stats.outliers} species=[${members}]`;
}

module.exports = { evaluateMetrics, speciesCounts, renderStats };
