"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function opInit(fleet, log, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const shipId = args[0];
  if (!parser.validId(shipId)) {
    return "ERR ARG";
  }
  const fuel = parser.parseRange(args[1], 0, 9999);
  const hull = parser.parseRange(args[2], 1, store.HULL_CAP);
  if (fuel === null || hull === null) {
    return "ERR ARG";
  }
  if (store.findShip(fleet, shipId) !== null) {
    return "ERR DUP_ID";
  }
  if (fleet.ships.length >= store.MAX_SHIPS) {
    return "ERR FULL";
  }
  history.push(log, fleet);
  store.addShip(fleet, shipId, fuel, hull);
  return "INIT " + shipId + " pos=SOL fuel=" + fuel + " hull=" + hull;
}

function opVisit(fleet, log, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const shipId = args[0];
  if (!parser.validId(shipId)) {
    return "ERR ARG";
  }
  const ship = store.findShip(fleet, shipId);
  if (ship === null) {
    return "ERR NO_SHIP";
  }
  if (ship.status !== "ok") {
    return "ERR LOST";
  }
  const bodyIdx = store.findBody(args[1]);
  if (bodyIdx < 0) {
    return "ERR NO_BODY";
  }
  if (bodyIdx === ship.pos) {
    return "ERR SAME";
  }
  const cost = store.travelCost(ship.pos, bodyIdx);
  if (ship.fuel < cost) {
    return "ERR FUEL";
  }
  history.push(log, fleet);
  ship.fuel -= cost;
  ship.pos = bodyIdx;
  ship.visited[bodyIdx] = 1;
  let hazard = store.BODIES[bodyIdx].hazard;
  while (hazard > 0) {
    ship.hull -= 1;
    hazard -= 1;
    if (ship.hull <= 0) {
      ship.hull = 0;
      ship.status = "lost";
      break;
    }
  }
  return "VISIT " + shipId + " " + store.BODIES[bodyIdx].code + " cost=" + cost +
    " fuel=" + ship.fuel + " hull=" + ship.hull + " status=" + ship.status;
}

function opScan(fleet, log, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const shipId = args[0];
  if (!parser.validId(shipId)) {
    return "ERR ARG";
  }
  const ship = store.findShip(fleet, shipId);
  if (ship === null) {
    return "ERR NO_SHIP";
  }
  if (ship.status !== "ok") {
    return "ERR LOST";
  }
  const bodyIdx = ship.pos;
  if (bodyIdx === 0) {
    return "ERR NO_DATA";
  }
  if (ship.scanned[bodyIdx] !== 0) {
    return "ERR DUP_SCAN";
  }
  const gain = store.BODIES[bodyIdx].sci;
  if (gain <= 0) {
    return "ERR NO_DATA";
  }
  history.push(log, fleet);
  ship.science += gain;
  ship.scans += 1;
  ship.scanned[bodyIdx] = 1;
  return "SCAN " + shipId + " " + store.BODIES[bodyIdx].code + " gain=" + gain +
    " science=" + ship.science + " scans=" + ship.scans;
}

function opRepair(fleet, log, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const shipId = args[0];
  if (!parser.validId(shipId)) {
    return "ERR ARG";
  }
  const units = parser.parseRange(args[1], 1, 50);
  if (units === null) {
    return "ERR ARG";
  }
  const ship = store.findShip(fleet, shipId);
  if (ship === null) {
    return "ERR NO_SHIP";
  }
  if (ship.status !== "ok") {
    return "ERR LOST";
  }
  const space = store.HULL_CAP - ship.hull;
  const budget = Math.floor(ship.fuel / 3);
  let repaired = units;
  if (repaired > space) {
    repaired = space;
  }
  if (repaired > budget) {
    repaired = budget;
  }
  if (repaired <= 0) {
    return "ERR NO_RESOURCE";
  }
  history.push(log, fleet);
  ship.hull += repaired;
  ship.fuel -= repaired * 3;
  return "REPAIR " + shipId + " units=" + repaired + " hull=" + ship.hull +
    " fuel=" + ship.fuel;
}

module.exports = {
  opInit,
  opVisit,
  opScan,
  opRepair,
};
