"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function power(unit) {
  return unit.count * store.UNIT_ATK[unit.type];
}

function compareUnits(left, right) {
  const diff = power(right) - power(left);
  if (diff !== 0) {
    return diff;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rank(state, limit, terrName) {
  if (!state.inited) {
    return [parser.error("NOT_INIT")];
  }
  if (terrName !== null && store.findTerr(state, terrName) === null) {
    return [parser.error("NO_TERR")];
  }
  const pool = query.filterUnits(state, terrName);
  pool.sort(compareUnits);
  const shown = limit < pool.length ? limit : pool.length;
  const lines = ["RANK " + shown];
  let index = 0;
  while (index < shown) {
    const unit = pool[index];
    lines.push((index + 1) + " " + unit.id + " " + unit.type + " " +
      unit.count + " " + power(unit) + " " + unit.terr);
    index += 1;
  }
  return lines;
}

module.exports = { power, compareUnits, rank };
