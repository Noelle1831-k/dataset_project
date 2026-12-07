"use strict";

const { ParseError } = require("./parser");
const { ZONE_COUNT } = require("./store");

function summarise(world) {
  let count = 0;
  let alive = 0;
  let total = 0;
  const zones = {};
  for (const s of world.survivors) {
    count += 1;
    total += s.score;
    if (s.alive) {
      alive += 1;
    }
    if (Object.prototype.hasOwnProperty.call(zones, s.zone)) {
      zones[s.zone] += 1;
    } else {
      zones[s.zone] = 1;
    }
  }
  return { count: count, alive: alive, total: total, zones: zones };
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function busiestZone(zones) {
  let best = -1;
  let bestCount = 0;
  for (let zone = 0; zone < ZONE_COUNT; zone += 1) {
    const count = Object.prototype.hasOwnProperty.call(zones, zone) ? zones[zone] : 0;
    if (count > bestCount) {
      bestCount = count;
      best = zone;
    }
  }
  return best;
}

function cmdStats(world, tokens) {
  if (tokens.length !== 1) {
    throw new ParseError("ARG");
  }
  const summary = summarise(world);
  const down = summary.count - summary.alive;
  let avg = 0;
  let median = 0;
  if (summary.count > 0) {
    avg = Math.floor(summary.total / summary.count);
    const scores = world.survivors.map((s) => s.score);
    median = medianScore(scores);
  }
  return "STATS " + summary.count + " " + summary.alive + " " + down + " " +
    summary.total + " " + avg + " " + median + " " +
    busiestZone(summary.zones) + " " + world.escaped;
}

module.exports = { summarise, medianScore, busiestZone, cmdStats };
