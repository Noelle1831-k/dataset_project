"use strict";

const ranking = require("./ranking");

function fleetTotals(state) {
  const devs = state.devices;
  const vulns = state.vulns;
  let opens = 0;
  let patched = 0;
  let blocked = 0;
  for (let i = 0; i < vulns.length; i += 1) {
    if (vulns[i].patched) {
      patched += 1;
    } else {
      opens += 1;
    }
  }
  for (let i = 0; i < state.attempts.length; i += 1) {
    if (state.attempts[i].verdict === "BLOCK") {
      blocked += 1;
    }
  }
  return [devs.length, vulns.length, opens, patched, blocked];
}

function scoreVector(state) {
  const values = [];
  for (let i = 0; i < state.devices.length; i += 1) {
    values.push(ranking.scoreDevice(state, state.devices[i]));
  }
  values.sort((a, b) => a - b);
  return values;
}

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function topDevice(state) {
  const pairs = ranking.scoreAll(state);
  if (pairs.length === 0) {
    return "-";
  }
  pairs.sort(ranking.comparePairs);
  return pairs[0][0];
}

function renderStats(state) {
  const [nDev, nVuln, opens, patched, blocked] = fleetTotals(state);
  const values = scoreVector(state);
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  let mean = 0;
  if (nDev > 0) {
    mean = Math.floor(total / nDev);
  }
  const median = medianLower(values);
  const parts = [
    "STATS",
    "dev=" + nDev,
    "vuln=" + nVuln,
    "open=" + opens,
    "patched=" + patched,
    "blocked=" + blocked,
    "total=" + total,
    "mean=" + mean,
    "median=" + median,
    "top=" + topDevice(state),
  ];
  return [parts.join(" ")];
}

module.exports = { fleetTotals, scoreVector, medianLower, topDevice, renderStats };
