"use strict";

function scanFrequency(dataset) {
  const counts = new Map();
  for (const value of dataset.values) {
    counts.set(value, (counts.get(value) || 0) + 1);
  }
  const rows = Array.from(counts.entries()).map(([value, count]) => ({ value, count }));
  rows.sort((left, right) => right.count - left.count || left.value - right.value);
  return rows;
}

function resolveLeaderboard(dataset, limit) {
  return scanFrequency(dataset).slice(0, limit);
}

function applyRangeScan(dataset, low, high) {
  let inside = 0;
  let below = 0;
  let above = 0;
  for (const value of dataset.values) {
    if (value < low) {
      below += 1;
    } else if (value > high) {
      above += 1;
    } else {
      inside += 1;
    }
  }
  return { inside, below, above };
}

function resolveExtremes(dataset) {
  let smallest = dataset.values[0];
  let largest = dataset.values[0];
  for (const value of dataset.values) {
    if (value < smallest) {
      smallest = value;
    }
    if (value > largest) {
      largest = value;
    }
  }
  return { smallest, largest };
}

module.exports = { scanFrequency, resolveLeaderboard, applyRangeScan, resolveExtremes };
