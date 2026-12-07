"use strict";

const parser = require("./parser");

const HISTORY_CAP = 200;

function cloneShip(ship) {
  return {
    id: ship.id,
    fuel: ship.fuel,
    hull: ship.hull,
    pos: ship.pos,
    science: ship.science,
    scans: ship.scans,
    status: ship.status,
    visited: ship.visited.slice(),
    scanned: ship.scanned.slice(),
  };
}

function cloneStore(src) {
  const fleet = [];
  for (let i = 0; i < src.ships.length; i += 1) {
    fleet.push(cloneShip(src.ships[i]));
  }
  return { ships: fleet };
}

function push(historyLog, current) {
  historyLog.push(cloneStore(current));
  if (historyLog.length > HISTORY_CAP) {
    historyLog.shift();
  }
}

function depth(historyLog) {
  return historyLog.length;
}

function restore(current, snapshot) {
  const fleet = [];
  for (let i = 0; i < snapshot.ships.length; i += 1) {
    fleet.push(cloneShip(snapshot.ships[i]));
  }
  current.ships = fleet;
}

function opUndo(current, historyLog, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const count = parser.parseRange(args[0], 1, HISTORY_CAP);
  if (count === null) {
    return "ERR ARG";
  }
  if (historyLog.length === 0) {
    return "ERR NO_HISTORY";
  }
  let applied = 0;
  while (applied < count && depth(historyLog) > 0) {
    const snapshot = historyLog.pop();
    restore(current, snapshot);
    applied += 1;
  }
  return "UNDO " + applied + " depth=" + historyLog.length;
}

module.exports = {
  HISTORY_CAP,
  cloneShip,
  cloneStore,
  push,
  depth,
  restore,
  opUndo,
};
