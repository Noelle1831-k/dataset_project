"use strict";

const store = require("./store");
const parser = require("./parser");

function scoreDevice(state, dev) {
  let total = parser.classBase(dev.cls) + dev.crit * 30;
  const vulns = store.deviceVulns(state, dev.id);
  for (let i = 0; i < vulns.length; i += 1) {
    const vuln = vulns[i];
    if (vuln.patched) {
      total += 5;
    } else {
      total += vuln.sev * 20 + Math.floor(vuln.cvss / 100);
    }
  }
  total += 15 * store.verdictCount(state, dev.id, "BLOCK");
  total += 5 * store.verdictCount(state, dev.id, "DENY");
  return total;
}

function scoreAll(state) {
  const pairs = [];
  for (let i = 0; i < state.devices.length; i += 1) {
    const dev = state.devices[i];
    pairs.push([dev.id, scoreDevice(state, dev)]);
  }
  return pairs;
}

function orderKey(pair) {
  return [-pair[1], pair[0]];
}

function comparePairs(a, b) {
  if (a[1] !== b[1]) {
    return b[1] - a[1];
  }
  if (a[0] < b[0]) {
    return -1;
  }
  if (a[0] > b[0]) {
    return 1;
  }
  return 0;
}

function rankDevices(state, k) {
  const pairs = scoreAll(state).sort(comparePairs);
  let limit = k;
  if (limit > pairs.length) {
    limit = pairs.length;
  }
  return pairs.slice(0, limit);
}

function filterRank(state, cls, k) {
  const pairs = [];
  for (let i = 0; i < state.devices.length; i += 1) {
    const dev = state.devices[i];
    if (dev.cls === cls) {
      pairs.push([dev.id, scoreDevice(state, dev)]);
    }
  }
  pairs.sort(comparePairs);
  let limit = k;
  if (limit > pairs.length) {
    limit = pairs.length;
  }
  return pairs.slice(0, limit);
}

module.exports = {
  scoreDevice,
  scoreAll,
  orderKey,
  comparePairs,
  rankDevices,
  filterRank,
};
