"use strict";

const { MODES } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function p90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[index];
}

function calculate(trips) {
  const count = trips.length;
  const totalDistance = trips.reduce((sum, trip) => sum + trip.distance_m, 0);
  const totalDuration = trips.reduce((sum, trip) => sum + trip.duration_min, 0);
  const totalCost = trips.reduce((sum, trip) => sum + trip.cost_cents, 0);
  const meanCost = count ? Math.floor(totalCost / count) : 0;
  const costs = trips.map((trip) => trip.cost_cents);
  const durations = trips.map((trip) => trip.duration_min);
  const outliers = costs.filter((cost) => cost > 2 * meanCost).length;
  const counts = {};
  for (const mode of MODES) {
    counts[mode] = 0;
  }
  for (const trip of trips) {
    counts[trip.mode] += 1;
  }
  return {
    count, total_distance_m: totalDistance, total_duration_min: totalDuration,
    total_cost_cents: totalCost, mean_cost_cents: meanCost,
    median_cost_cents: median(costs), p90_duration_min: p90(durations),
    outliers, bus: counts.bus, car: counts.car, rail: counts.rail, walk: counts.walk,
  };
}

function formatFilter(trips) {
  const lines = [`FILTER count=${trips.length}`];
  for (const trip of trips) {
    lines.push(
      `TRIP id=${trip.id} mode=${trip.mode} origin=${trip.origin} `
      + `destination=${trip.destination} distance_m=${trip.distance_m} `
      + `duration_min=${trip.duration_min} cost_cents=${trip.cost_cents} seats=${trip.seats}`,
    );
  }
  return lines;
}

function formatPlan(trip, score) {
  return [
    `PLAN id=${trip.id} score=${score} mode=${trip.mode} `
    + `duration_min=${trip.duration_min} cost_cents=${trip.cost_cents}`,
  ];
}

function formatReport(trips) {
  const stats = calculate(trips);
  const keys = [
    "count", "total_distance_m", "total_duration_min", "total_cost_cents",
    "mean_cost_cents", "median_cost_cents", "p90_duration_min", "outliers",
    "bus", "car", "rail", "walk",
  ];
  return [`REPORT ${keys.map((key) => `${key}=${stats[key]}`).join(" ")}`];
}

module.exports = { calculate, formatFilter, formatPlan, formatReport };
