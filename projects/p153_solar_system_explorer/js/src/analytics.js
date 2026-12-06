"use strict";

function medianOfSorted(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function aggregateLine(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) {
    return "AGG count=0 sum=0 min=0 max=0 mean=0 median=0";
  }
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  return "AGG count=" + String(ordered.length) +
    " sum=" + String(total) +
    " min=" + String(ordered[0]) +
    " max=" + String(ordered[ordered.length - 1]) +
    " mean=" + String(Math.floor(total / ordered.length)) +
    " median=" + String(medianOfSorted(ordered));
}

function stats(store) {
  const lines = [];
  const tally = store.kindCounts();
  const kinds = Object.keys(tally).sort();
  for (const kind of kinds) {
    if (tally[kind] > 0) {
      lines.push("KIND " + kind + " " + String(tally[kind]));
    }
  }
  const bodies = store.sortedBodies();
  let totalRadius = 0;
  for (const body of bodies) {
    totalRadius += body.radius;
  }
  const distances = bodies.map((body) => body.distance);
  const ordered = distances.slice().sort((left, right) => left - right);
  let deepest = "-";
  let best = -1;
  for (const body of bodies) {
    const depth = store.depth(body.bid);
    if (depth > best) {
      best = depth;
      deepest = body.bid;
    }
  }
  lines.push("TOTAL bodies=" + String(bodies.length) +
    " radius=" + String(totalRadius) +
    " distance_mean=" + String(meanOf(distances)) +
    " distance_median=" + String(medianOfSorted(ordered)) +
    " deepest=" + deepest);
  return lines;
}

module.exports = { medianOfSorted, meanOf, aggregateLine, stats };
