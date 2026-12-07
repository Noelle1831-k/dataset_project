"use strict";

// Statistical rollups and one canonical report renderer.
const { createRegistry } = require("./registry");
const { activeRates, topBooking } = require("./search");

function meanRate(rates) {
  if (rates.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of rates) {
    total += value;
  }
  return Math.floor(total / rates.length);
}

function medianRate(rates) {
  if (rates.length === 0) {
    return 0;
  }
  const ordered = rates.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(state) {
  const active = createRegistry(state.records).active();
  const rates = activeRates(state.records);
  return {
    activeCount: active.length,
    occupancyBp: Math.floor(active.length * 10000 / state.rooms),
    mean: meanRate(rates),
    median: medianRate(rates),
    top: topBooking(state.records),
  };
}

function renderReport(state) {
  if (!state.initialized) {
    return "ERR EMPTY";
  }
  const values = evaluateMetrics(state);
  return (`REPORT cash=${state.cash} day=${state.day} ` +
    `rating=${state.rating} active=${values.activeCount} ` +
    `completed=${state.completed} cancelled=${state.cancelled} ` +
    `revenue=${state.revenue} occupancy_bp=${values.occupancyBp} ` +
    `mean_rate=${values.mean} median_rate=${values.median} top=${values.top}`);
}

module.exports = { meanRate, medianRate, evaluateMetrics, renderReport };
