"use strict";

const parser = require("./parser");
const store = require("./store");

function rankKey(left, right) {
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  if (left.sector !== right.sector) {
    return left.sector - right.sector;
  }
  return left.id - right.id;
}

function rank(world, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  let limit = parser.parsePositive(tokens[1]);
  if (limit === null) {
    return ["ERR ARGS"];
  }
  const rows = [];
  for (const unit of world.units) {
    if (unit.status === store.ACTIVE) {
      rows.push(unit);
    }
  }
  rows.sort(rankKey);
  if (limit > rows.length) {
    limit = rows.length;
  }
  const out = ["RANK " + limit];
  let pos = 1;
  for (const unit of rows.slice(0, limit)) {
    out.push("R " + pos + " " + unit.id + " " + unit.name + " " + unit.power);
    pos += 1;
  }
  return out;
}

module.exports = { rank, rankKey };
