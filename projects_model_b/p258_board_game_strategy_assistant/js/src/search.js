"use strict";

const { FACTIONS, unitLine } = require("./domain");
const {
  LexError, optionalInteger, optionalToken, parseToken, requireFields,
} = require("./lexer");

const SORT_MODES = ["power", "supply", "x", "y", "id"];
const STATUS_MODES = ["ANY", "ACTIVE", "ROUTED"];

function sortKey(unit, mode) {
  if (mode === "power") {
    return [-unit.power, -unit.supply, unit.x, unit.y, unit.uid];
  }
  if (mode === "supply") {
    return [-unit.supply, -unit.power, unit.x, unit.y, unit.uid];
  }
  if (mode === "x") {
    return [unit.x, unit.y, -unit.power, -unit.supply, unit.uid];
  }
  if (mode === "y") {
    return [unit.y, unit.x, -unit.power, -unit.supply, unit.uid];
  }
  return [unit.uid];
}

function compareKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] < right[index]) {
      return -1;
    }
    if (left[index] > right[index]) {
      return 1;
    }
  }
  return 0;
}

function matches(unit, faction, minPower, status) {
  if (unit.faction !== faction) {
    return false;
  }
  if (unit.power < minPower) {
    return false;
  }
  if (status !== "ANY" && unit.status !== status) {
    return false;
  }
  return true;
}

function createSearch() {
  function filter(repository, fields) {
    requireFields(fields, ["faction"]);
    const faction = parseToken(fields.faction);
    if (!FACTIONS.includes(faction)) {
      throw new LexError("BAD_ARG");
    }
    const minPower = optionalInteger(fields, "min_power", 0, 0, 1000);
    const status = optionalToken(fields, "status", "ACTIVE", STATUS_MODES);
    const mode = optionalToken(fields, "sort", "power", SORT_MODES);
    const limit = optionalInteger(fields, "limit", 5, 1, 50);
    const selected = repository.allUnits()
      .filter((unit) => matches(unit, faction, minPower, status));
    selected.sort((left, right) =>
      compareKeys(sortKey(left, mode), sortKey(right, mode)));
    const shown = selected.slice(0, limit);
    const lines = [`RESULT count=${selected.length} shown=${shown.length}`];
    for (const unit of shown) {
      lines.push(unitLine(unit));
    }
    return lines;
  }

  return { filter };
}

module.exports = { createSearch, sortKey, matches };
