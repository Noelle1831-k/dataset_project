"use strict";

const parser = require("./parser");
const store = require("./store");

const FILTERS = ["all", "scanned", "unscanned", "hazard", "reachable"];

function bodyOrder() {
  const order = [];
  for (let i = 0; i < store.bodyCount(); i += 1) {
    order.push(i);
  }
  order.sort(function (left, right) {
    if (store.BODIES[left].dist !== store.BODIES[right].dist) {
      return store.BODIES[left].dist - store.BODIES[right].dist;
    }
    if (store.BODIES[left].code < store.BODIES[right].code) {
      return -1;
    }
    return store.BODIES[left].code > store.BODIES[right].code ? 1 : 0;
  });
  return order;
}

function matches(mode, bodyIdx, ship) {
  const body = store.BODIES[bodyIdx];
  if (mode === "scanned") {
    return ship.scanned[bodyIdx] === 1;
  }
  if (mode === "unscanned") {
    if (bodyIdx === 0) {
      return false;
    }
    return ship.scanned[bodyIdx] === 0;
  }
  if (mode === "hazard") {
    return body.hazard > 0;
  }
  if (mode === "reachable") {
    return store.travelCost(ship.pos, bodyIdx) <= ship.fuel;
  }
  return true;
}

function bodyLine(bodyIdx, ship) {
  const body = store.BODIES[bodyIdx];
  const cost = store.travelCost(ship.pos, bodyIdx);
  return "BODY " + body.code + " kind=" + body.kind + " dist=" + body.dist +
    " sci=" + body.sci + " parent=" + body.parent + " visited=" +
    ship.visited[bodyIdx] + " scanned=" + ship.scanned[bodyIdx] +
    " cost=" + cost;
}

function opCatalog(fleet, args) {
  if (args.length < 1 || args.length > 2) {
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
  let mode = "all";
  if (args.length === 2) {
    mode = args[1];
    if (!FILTERS.includes(mode)) {
      return "ERR ARG";
    }
  }
  const lines = [];
  const order = bodyOrder();
  for (let i = 0; i < order.length; i += 1) {
    const bodyIdx = order[i];
    if (matches(mode, bodyIdx, ship)) {
      lines.push(bodyLine(bodyIdx, ship));
    }
  }
  const header = "CATALOG " + shipId + " " + mode + " count=" + lines.length;
  if (lines.length === 0) {
    return header;
  }
  return header + "\n" + lines.join("\n");
}

module.exports = {
  FILTERS,
  bodyOrder,
  matches,
  bodyLine,
  opCatalog,
};
