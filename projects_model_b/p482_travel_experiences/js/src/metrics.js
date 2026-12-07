"use strict";

const lexer = require("./lexer");

const ACTIVE = "active";
const PAUSED = "paused";

function medianCost(costs) {
  // Exact integer median; even counts floor the mean of the two middles.
  const size = costs.length;
  if (size === 0) {
    return 0;
  }
  const ordered = costs.slice().sort((a, b) => a - b);
  if (size % 2 === 1) {
    return ordered[Math.floor(size / 2)];
  }
  const left = ordered[size / 2 - 1];
  const right = ordered[size / 2];
  return Math.floor((left + right) / 2);
}

function percentileCost(costs, percent) {
  // Nearest-lower-rank percentile over an ascending integer sample.
  const size = costs.length;
  if (size === 0) {
    return 0;
  }
  const ordered = costs.slice().sort((a, b) => a - b);
  const index = Math.floor(((size - 1) * percent) / 100);
  return ordered[index];
}

function countOutliers(entries, meanCost) {
  const threshold = meanCost * 2;
  let total = 0;
  for (const exp of entries) {
    if (exp.cost > threshold) {
      total += 1;
    }
  }
  return total;
}

function computeReport(entries) {
  // Aggregate catalog counters and integer statistics into one object.
  const size = entries.length;
  if (size === 0) {
    throw lexer.fail("EMPTY");
  }
  let totalCost = 0;
  let totalRevenue = 0;
  let totalSlots = 0;
  let capacity = 0;
  let ratingSum = 0;
  let active = 0;
  let paused = 0;
  const costs = [];
  for (const exp of entries) {
    totalCost += exp.cost;
    totalRevenue += exp.revenue;
    totalSlots += exp.slots;
    capacity += exp.slots + exp.bookings;
    ratingSum += ratingBpOf(exp);
    costs.push(exp.cost);
    if (exp.status === ACTIVE) {
      active += 1;
    } else if (exp.status === PAUSED) {
      paused += 1;
    }
  }
  const meanCost = Math.floor(totalCost / size);
  return {
    count: size,
    active,
    paused,
    slots: totalSlots,
    capacity,
    cost: totalCost,
    revenue: totalRevenue,
    meanCost,
    medianCost: medianCost(costs),
    p90Cost: percentileCost(costs, 90),
    meanRatingBp: Math.floor(ratingSum / size),
    outliers: countOutliers(entries, meanCost),
  };
}

function ratingBpOf(exp) {
  // Local mirror of the basis-point average to avoid a cyclic import.
  if (exp.ratingCount === 0) {
    return 0;
  }
  return Math.floor((exp.ratingSum * 10000) / exp.ratingCount);
}

function renderReport(entries) {
  // Render the single REPORT line from the computed statistics.
  const stats = computeReport(entries);
  return [`REPORT count=${stats.count} active=${stats.active} paused=${stats.paused} `
    + `slots=${stats.slots} capacity=${stats.capacity} cost=${stats.cost} `
    + `revenue=${stats.revenue} mean_cost=${stats.meanCost} `
    + `median_cost=${stats.medianCost} p90_cost=${stats.p90Cost} `
    + `mean_rating_bp=${stats.meanRatingBp} outliers=${stats.outliers}`];
}

module.exports = { medianCost, percentileCost, countOutliers, computeReport, renderReport };
