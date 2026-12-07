"use strict";

const store = require("./store");

function collectPoints(state) {
  const points = [];
  for (const event of state.events) {
    points.push(event.points);
  }
  return points;
}

function floorMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function numericAscend(left, right) {
  return left - right;
}

function lowerMedian(points) {
  if (points.length === 0) {
    return 0;
  }
  const ordered = points.slice().sort(numericAscend);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function buckets(points) {
  const counts = {};
  for (const value of points) {
    const key = String(value);
    if (Object.prototype.hasOwnProperty.call(counts, key)) {
      counts[key] += 1;
    } else {
      counts[key] = 1;
    }
  }
  const keys = Object.keys(counts).map((key) => parseInt(key, 10));
  keys.sort(numericAscend);
  const rows = [];
  for (const key of keys) {
    rows.push([key, counts[String(key)]]);
  }
  return rows;
}

function handleStats(state, args) {
  if (!state.active) {
    return ["ERR STATE"];
  }
  if (args.length !== 0) {
    return ["ERR STATS_ARGS"];
  }
  const points = collectPoints(state);
  const total = store.totalPoints(state);
  const home = store.teamScore(state, store.HOME);
  const away = store.teamScore(state, store.AWAY);
  let lead = home - away;
  if (lead < 0) {
    lead = -lead;
  }
  let maximum = 0;
  for (const value of points) {
    if (value > maximum) {
      maximum = value;
    }
  }
  const count = points.length;
  const lines = [
    "OK STATS events=" +
      count +
      " home=" +
      home +
      " away=" +
      away +
      " lead=" +
      lead +
      " mean=" +
      floorMean(total, count) +
      " median=" +
      lowerMedian(points) +
      " max=" +
      maximum,
  ];
  for (const row of buckets(points)) {
    lines.push("BUCKET " + row[0] + " " + row[1]);
  }
  return lines;
}

module.exports = { collectPoints, floorMean, lowerMedian, buckets, handleStats };
