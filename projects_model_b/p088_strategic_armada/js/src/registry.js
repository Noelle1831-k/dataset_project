"use strict";
const { MAX_SHIPS, snapshotShip, restoreShip } = require("./domain");
const { CommandError } = require("./lexer");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const ships = new Map();
  return {
    add(ship) {
      if (ships.has(ship.ident)) throw new CommandError("DUPLICATE");
      if (ships.size >= MAX_SHIPS) throw new CommandError("LIMIT");
      ships.set(ship.ident, ship);
    },
    lookup(ident) {
      const ship = ships.get(ident);
      if (ship === undefined) throw new CommandError("NOT_FOUND");
      return ship;
    },
    count() {
      return ships.size;
    },
    allShips() {
      return Array.from(ships.values()).sort((a, b) => compareText(a.ident, b.ident));
    },
    counts() {
      const result = { ready: 0, deployed: 0, destroyed: 0, damaged: 0 };
      for (const ship of ships.values()) {
        result[ship.status] += 1;
        if (ship.status !== "destroyed" && ship.hull < ship.max_hull) result.damaged += 1;
      }
      return result;
    },
    export() {
      return Array.from(ships.values()).sort((a, b) => compareText(a.ident, b.ident))
        .map((ship) => snapshotShip(ship));
    },
    importSnapshot(rows) {
      ships.clear();
      for (const row of rows) ships.set(row.ident, restoreShip(row));
    },
  };
}

module.exports = { createRegistry, compareText };
