"use strict";

const parser = require("./parser");

function sortTimes(times) {
  const ordered = [];
  for (let i = 0; i < times.length; i += 1) {
    ordered.push(times[i]);
  }
  for (let index = 1; index < ordered.length; index += 1) {
    const value = ordered[index];
    let slot = index - 1;
    while (slot >= 0 && ordered[slot] > value) {
      ordered[slot + 1] = ordered[slot];
      slot -= 1;
    }
    ordered[slot + 1] = value;
  }
  return ordered;
}

function medianMs(ordered) {
  const count = ordered.length;
  if (count === 0) {
    return null;
  }
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function dash(value) {
  if (value === null || value === undefined || value < 0) {
    return "-";
  }
  return String(value);
}

function cmdStats(store, stack, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const lengths = [];
  for (let i = 0; i < store.laps.length; i += 1) {
    lengths.push(store.laps[i].ms);
  }
  const ordered = sortTimes(lengths);
  const count = ordered.length;
  let mean = null;
  if (count > 0) {
    let total = 0;
    for (let i = 0; i < count; i += 1) {
      total += ordered[i];
    }
    mean = Math.floor(total / count);
  }
  const best = count > 0 ? ordered[0] : -1;
  const worst = count > 0 ? ordered[count - 1] : -1;
  let line = "STATS cars=" + store.cars.length;
  line += " tracks=" + store.tracks.length;
  line += " laps=" + count;
  line += " mean=" + dash(mean);
  line += " median=" + dash(medianMs(ordered));
  line += " best=" + dash(best);
  line += " worst=" + dash(worst);
  return [line];
}

module.exports = { sortTimes, medianMs, dash, cmdStats };
