"use strict";

const parser = require("./parser");
const store = require("./store");

function byId(left, right) {
  return left.id - right.id;
}

function byPower(left, right) {
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  return left.id - right.id;
}

function rowsToLines(header, rows) {
  const out = [header];
  for (const unit of rows) {
    out.push("Q " + unit.id + " " + unit.name + " " + unit.power);
  }
  return out;
}

function query(world, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return ["ERR ARGS"];
  }
  const mode = tokens[1].toLowerCase();
  if (mode === "sector") {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const sector = parser.parsePositive(tokens[2]);
    if (sector === null || sector > world.sectors) {
      return ["ERR SECTOR"];
    }
    const rows = [];
    for (const unit of world.units) {
      if (unit.status === store.ACTIVE && unit.sector === sector) {
        rows.push(unit);
      }
    }
    rows.sort(byPower);
    return rowsToLines("QUERY sector " + sector + " " + rows.length, rows);
  }
  if (mode === "name") {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const prefix = tokens[2];
    const rows = [];
    for (const unit of world.units) {
      if (prefix.length === 0 || unit.name.startsWith(prefix)) {
        rows.push(unit);
      }
    }
    rows.sort(byId);
    return rowsToLines("QUERY name " + prefix + " " + rows.length, rows);
  }
  if (mode === "status") {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const label = tokens[2].toUpperCase();
    let status = -1;
    if (label === "ACTIVE") {
      status = store.ACTIVE;
    } else if (label === "DEFEATED") {
      status = store.DEFEATED;
    } else {
      return ["ERR ARGS"];
    }
    const rows = [];
    for (const unit of world.units) {
      if (unit.status === status) {
        rows.push(unit);
      }
    }
    rows.sort(byId);
    return rowsToLines("QUERY status " + label + " " + rows.length, rows);
  }
  return ["ERR QUERY"];
}

module.exports = { query, byId, byPower };
