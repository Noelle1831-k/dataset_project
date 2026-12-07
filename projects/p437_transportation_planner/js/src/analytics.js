"use strict";

const query = require("./query");

function computeStats(routes) {
  const result = {
    count: routes.length,
    totalDist: 0,
    totalDur: 0,
    totalCost: 0,
    meanCost: 0,
    medianCost: 0,
    outliers: 0
  };
  if (result.count === 0) {
    return result;
  }
  const costs = [];
  for (const route of routes) {
    result.totalDist += route.dist;
    result.totalDur += route.dur;
    result.totalCost += route.cost;
    costs.push(route.cost);
  }
  result.meanCost = Math.floor(result.totalCost / result.count);
  costs.sort((left, right) => left - right);
  result.medianCost = costs[Math.floor((result.count - 1) / 2)];
  for (const value of costs) {
    if (value * result.count > 2 * result.totalCost) {
      result.outliers += 1;
    }
  }
  return result;
}

function formatStats(mode, result) {
  return ["OK", "STATS", mode, String(result.count), String(result.totalDist),
    String(result.totalDur), String(result.totalCost), String(result.meanCost),
    String(result.medianCost), String(result.outliers)].join(" ");
}

function statsCommand(state, mode) {
  return formatStats(mode, computeStats(query.byMode(state, mode)));
}

function summarizeTotals(state, mode) {
  const result = computeStats(query.byMode(state, mode));
  return { count: result.count, totalCost: result.totalCost };
}

module.exports = { computeStats, formatStats, statsCommand, summarizeTotals };
