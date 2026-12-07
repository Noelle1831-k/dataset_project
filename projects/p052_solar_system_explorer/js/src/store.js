"use strict";

const MAX_SHIPS = 40;
const HULL_CAP = 100;

const BODIES = [
  { code: "SOL", kind: "star", dist: 0, sci: 0, parent: "-", hazard: 0 },
  { code: "MER", kind: "planet", dist: 58, sci: 4, parent: "-", hazard: 2 },
  { code: "VEN", kind: "planet", dist: 108, sci: 6, parent: "-", hazard: 3 },
  { code: "EAR", kind: "planet", dist: 150, sci: 9, parent: "-", hazard: 0 },
  { code: "LUN", kind: "moon", dist: 150, sci: 7, parent: "EAR", hazard: 1 },
  { code: "MAR", kind: "planet", dist: 228, sci: 8, parent: "-", hazard: 1 },
  { code: "JUP", kind: "planet", dist: 778, sci: 14, parent: "-", hazard: 2 },
  { code: "EUR", kind: "moon", dist: 778, sci: 12, parent: "JUP", hazard: 3 },
  { code: "SAT", kind: "planet", dist: 1427, sci: 13, parent: "-", hazard: 0 },
  { code: "TIT", kind: "moon", dist: 1427, sci: 15, parent: "SAT", hazard: 2 },
  { code: "NEP", kind: "planet", dist: 4495, sci: 11, parent: "-", hazard: 4 },
];

function bodyCount() {
  return BODIES.length;
}

function findBody(code) {
  for (let i = 0; i < BODIES.length; i += 1) {
    if (BODIES[i].code === code) {
      return i;
    }
  }
  return -1;
}

function travelCost(fromIdx, toIdx) {
  if (fromIdx === toIdx) {
    return 0;
  }
  let delta = BODIES[fromIdx].dist - BODIES[toIdx].dist;
  if (delta < 0) {
    delta = -delta;
  }
  return Math.floor((delta * 3) / 100) + 1;
}

function newStore() {
  return { ships: [] };
}

function findShip(store, shipId) {
  for (let i = 0; i < store.ships.length; i += 1) {
    if (store.ships[i].id === shipId) {
      return store.ships[i];
    }
  }
  return null;
}

function makeShip(shipId, fuel, hull) {
  const visited = new Array(bodyCount()).fill(0);
  const scanned = new Array(bodyCount()).fill(0);
  visited[0] = 1;
  return {
    id: shipId,
    fuel: fuel,
    hull: hull,
    pos: 0,
    science: 0,
    scans: 0,
    status: "ok",
    visited: visited,
    scanned: scanned,
  };
}

function addShip(store, shipId, fuel, hull) {
  if (store.ships.length >= MAX_SHIPS) {
    return null;
  }
  const ship = makeShip(shipId, fuel, hull);
  store.ships.push(ship);
  return ship;
}

module.exports = {
  MAX_SHIPS,
  HULL_CAP,
  BODIES,
  bodyCount,
  findBody,
  travelCost,
  newStore,
  findShip,
  makeShip,
  addShip,
};
