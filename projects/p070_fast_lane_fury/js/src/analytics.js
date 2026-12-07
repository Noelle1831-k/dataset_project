"use strict";

function collectTimes(state) {
  const times = [];
  for (let i = 0; i < state.results.length; i += 1) {
    times.push(state.results[i].ms);
  }
  return times;
}

function medianOf(ordered) {
  const n = ordered.length;
  if (n === 0) {
    return null;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function stats(state) {
  const times = collectTimes(state);
  const out = { cars: state.cars.length, races: times.length,
    best: null, worst: null, mean: null, median: null };
  if (times.length === 0) {
    return out;
  }
  const ordered = times.slice().sort((left, right) => left - right);
  let total = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    total += ordered[i];
  }
  out.best = ordered[0];
  out.worst = ordered[ordered.length - 1];
  out.mean = Math.floor(total / ordered.length);
  out.median = medianOf(ordered);
  return out;
}

function slot(value) {
  if (value === null || value === undefined) {
    return "-";
  }
  return String(value);
}

function formatStats(out) {
  return "STATS cars=" + out.cars + " races=" + out.races + " best=" + slot(out.best) +
    " worst=" + slot(out.worst) + " mean=" + slot(out.mean) +
    " median=" + slot(out.median);
}

module.exports = { collectTimes, medianOf, stats, slot, formatStats };
