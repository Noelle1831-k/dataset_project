"use strict";

// Integer statistical rollups and canonical report formatting.

function medianCost(costs) {
  if (costs.length === 0) {
    return 0;
  }
  const ordered = costs.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentileCost(costs, percent) {
  if (costs.length === 0) {
    return 0;
  }
  const ordered = costs.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  return ordered[Math.max(0, rank - 1)];
}

function evaluateMetrics(costs) {
  const total = costs.reduce((sum, value) => sum + value, 0);
  const count = costs.length;

  function average() {
    return count === 0 ? 0 : Math.floor(total / count);
  }

  function summary(vehicleCount) {
    return {
      vehicles: vehicleCount,
      services: count,
      cost: total,
      avg: average(),
      median: medianCost(costs),
      p90: percentileCost(costs, 90),
    };
  }

  return { total, count, average, summary };
}

function renderSummary(summary) {
  return (
    `REPORT vehicles=${summary.vehicles} services=${summary.services} ` +
    `cost=${summary.cost} avg=${summary.avg} median=${summary.median} ` +
    `p90=${summary.p90}`
  );
}

function renderRank(position, row) {
  return `RANK ${position} id=${row.id} services=${row.services} cost=${row.cost}`;
}

module.exports = { medianCost, percentileCost, evaluateMetrics, renderSummary, renderRank };
