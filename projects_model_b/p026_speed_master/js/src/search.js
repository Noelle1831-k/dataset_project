"use strict";

// Predicate scans, best-lap tables and multi-key leaderboards.
function bestTimes(registry, trackId) {
  // Fold every lap on a track into the fastest time per car.
  const table = {};
  const laps = registry.lapsOnTrack(trackId);
  for (let index = 0; index < laps.length; index += 1) {
    const lap = laps[index];
    if (!Object.prototype.hasOwnProperty.call(table, lap.car) || lap.time < table[lap.car]) {
      table[lap.car] = lap.time;
    }
  }
  return table;
}

function lapCounts(registry, trackId) {
  // Count attempts per car on a single circuit.
  const counts = {};
  const laps = registry.lapsOnTrack(trackId);
  for (let index = 0; index < laps.length; index += 1) {
    const car = laps[index].car;
    counts[car] = (counts[car] === undefined ? 0 : counts[car]) + 1;
  }
  return counts;
}

function compareEntries(left, right) {
  // Best time ascending, then identifier ascending.
  if (left[1] !== right[1]) {
    return left[1] - right[1];
  }
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  return 0;
}

function rank(registry, trackId, limit) {
  // Return the top-K (car, best) pairs ordered by time then id.
  const table = bestTimes(registry, trackId);
  const entries = Object.keys(table).map((car) => [car, table[car]]);
  entries.sort(compareEntries);
  return entries.slice(0, limit);
}

function formatRank(entries, registry, trackId) {
  // Render canonical RANK output lines.
  const counts = lapCounts(registry, trackId);
  const lines = [];
  for (let index = 0; index < entries.length; index += 1) {
    const carId = entries[index][0];
    const best = entries[index][1];
    const laps = counts[carId] === undefined ? 0 : counts[carId];
    lines.push("RANK pos=" + (index + 1) + " car=" + carId + " best=" + best + " laps=" + laps);
  }
  return lines;
}

function scanWithin(registry, trackId, ceiling) {
  // Predicate scan used by range checks and diagnostics.
  const selected = [];
  const laps = registry.lapsOnTrack(trackId);
  for (let index = 0; index < laps.length; index += 1) {
    if (laps[index].time <= ceiling) {
      selected.push(laps[index]);
    }
  }
  return selected;
}

module.exports = { bestTimes, lapCounts, rank, formatRank, scanWithin };
