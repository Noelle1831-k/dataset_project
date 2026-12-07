"use strict";

// Bounded snapshot stack backing the UNDO command.

const store = require("./store");

function snapshot(garage) {
  const drivers = [];
  for (const drv of garage.drivers) {
    drivers.push(Object.assign({}, drv));
  }
  return { track: garage.track, laps: garage.laps, drivers: drivers };
}

function push(garage) {
  garage.snapshots.push(snapshot(garage));
  while (garage.snapshots.length > store.MAX_SNAPSHOTS) {
    garage.snapshots.shift();
  }
}

function undo(garage) {
  if (garage.snapshots.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const row = garage.snapshots.pop();
  garage.track = row.track;
  garage.laps = row.laps;
  garage.drivers = row.drivers;
  return "OK UNDO";
}

function depth(garage) {
  return garage.snapshots.length;
}

module.exports = { snapshot, push, undo, depth };
