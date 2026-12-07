"use strict";

const parser = require("./parser");
const store = require("./store");

function shipScore(ship) {
  return ship.science * 10 + ship.scans * 7 + ship.fuel * 2 + ship.hull * 3;
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort(function (left, right) {
    return left - right;
  });
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function opReport(fleet, args) {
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
  const posCode = store.BODIES[ship.pos].code;
  const line = "REPORT " + shipId + " pos=" + posCode + " fuel=" + ship.fuel +
    " hull=" + ship.hull + " science=" + ship.science + " scans=" + ship.scans +
    " status=" + ship.status;
  return line + "\nSCORE " + shipId + " " + shipScore(ship);
}

function opStats(fleet, args) {
  if (args.length !== 0) {
    return "ERR SYNTAX";
  }
  const ships = fleet.ships;
  const total = ships.length;
  let scans = 0;
  let science = 0;
  let visited = 0;
  let lost = 0;
  for (let i = 0; i < ships.length; i += 1) {
    const ship = ships[i];
    scans += ship.scans;
    science += ship.science;
    for (let j = 0; j < ship.visited.length; j += 1) {
      visited += ship.visited[j];
    }
    if (ship.status === "lost") {
      lost += 1;
    }
  }
  let mean = 0;
  if (total > 0) {
    mean = Math.floor(science / total);
  }
  const median = medianOf(ships.map(function (ship) {
    return ship.science;
  }));
  let best = "-";
  if (ships.length > 0) {
    const top = ships.slice().sort(function (left, right) {
      const diff = shipScore(right) - shipScore(left);
      if (diff !== 0) {
        return diff;
      }
      if (left.id < right.id) {
        return -1;
      }
      return left.id > right.id ? 1 : 0;
    })[0];
    best = top.id;
  }
  return "STATS ships=" + total + " scans=" + scans + " science=" + science +
    " mean=" + mean + " median=" + median + " best=" + best + " lost=" + lost +
    " visited=" + visited;
}

module.exports = {
  shipScore,
  medianOf,
  opReport,
  opStats,
};
