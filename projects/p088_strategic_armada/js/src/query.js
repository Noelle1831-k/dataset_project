"use strict";

const parser = require("./parser");

function matches_sector(ship, sector) {
  if (sector < 0) {
    return true;
  }
  return ship.sector === sector;
}

function select_ships(state, sector) {
  const ships = [];
  for (const sid of state.ordered_ids()) {
    const ship = state.find(sid);
    if (ship === null) {
      continue;
    }
    if (!matches_sector(ship, sector)) {
      continue;
    }
    ships.push(ship);
  }
  return ships;
}

function sector_label(sector) {
  if (sector < 0) {
    return "*";
  }
  return String(sector);
}

function format_ship(ship) {
  return `SHIP ${ship.sid} ${ship.cls} power=${ship.power} hull=${ship.hull}`;
}

function cmd_query(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const sector = parser.parse_sector(args[0]);
  if (sector === null) {
    return ["ERR RANGE"];
  }
  const ships = select_ships(state, sector);
  const lines = [`OK QUERY ${sector_label(sector)} n=${ships.length}`];
  for (const ship of ships) {
    lines.push(format_ship(ship));
  }
  return lines;
}

module.exports = {
  matches_sector,
  select_ships,
  sector_label,
  format_ship,
  cmd_query,
};
