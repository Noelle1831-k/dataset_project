"use strict";

// Statistical rollups and canonical output formatters.
function percentileIndex(size, percentage) {
  // Locate a percentile slot using integer floor arithmetic.
  const index = Math.floor((size * percentage) / 100);
  if (index > size - 1) {
    return size - 1;
  }
  return index;
}

function summarise(times) {
  // Compute avg, lower median, p90 and best from non-negative integers.
  if (times.length === 0) {
    return undefined;
  }
  const ordered = times.slice().sort((left, right) => left - right);
  const size = ordered.length;
  let total = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    total += ordered[index];
  }
  return {
    n: size,
    avg: Math.floor(total / size),
    median: ordered[Math.floor((size - 1) / 2)],
    p90: ordered[percentileIndex(size, 90)],
    best: ordered[0],
  };
}

function formatReport(registry) {
  // Render the aggregate REPORT line for the current garage.
  const times = [];
  const laps = registry.allLaps();
  for (let index = 0; index < laps.length; index += 1) {
    times.push(laps[index].time);
  }
  const stats = summarise(times);
  if (stats === undefined) {
    return [];
  }
  const counts = registry.counts();
  return [
    "REPORT cars=" +
      counts.cars +
      " tracks=" +
      counts.tracks +
      " laps=" +
      counts.laps +
      " clean=" +
      counts.clean +
      " avg=" +
      stats.avg +
      " median=" +
      stats.median +
      " p90=" +
      stats.p90 +
      " best=" +
      stats.best,
  ];
}

function formatForm(carId, score, tier, laps) {
  // Render the canonical FORM line.
  return "FORM car=" + carId + " score=" + score + " tier=" + tier + " laps=" + laps;
}

module.exports = { percentileIndex, summarise, formatReport, formatForm };
