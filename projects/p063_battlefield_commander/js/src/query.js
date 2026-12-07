"use strict";

const { parseId, parseKind, parseSector, fail } = require("./parser");
const { activeUnits, findUnit, sectorUnits, terrainOf, unitPower, armyPower } = require("./store");

function unitLine(unit) {
  const status = unit.active && unit.troops > 0 ? "ACTIVE" : "INACTIVE";
  return "UNIT " + unit.id + " " + unit.kind + " " + unit.attack + " " +
    unit.defense + " " + unit.troops + " " + unit.sector + " " +
    terrainOf(unit.sector) + " " + status + " " + unitPower(unit);
}

function runQuery(state, args) {
  if (!state.initialized) {
    return fail("E_STATE");
  }
  if (args.length < 1) {
    return fail("E_ARGS");
  }
  const mode = args[0];
  if (mode === "list") {
    if (args.length !== 1) {
      return fail("E_ARGS");
    }
    const units = activeUnits(state).slice();
    units.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
    const lines = ["COUNT " + units.length];
    for (const unit of units) {
      lines.push(unitLine(unit));
    }
    return lines.join("\n");
  }
  if (mode === "unit") {
    if (args.length !== 2) {
      return fail("E_ARGS");
    }
    const unitId = parseId(args[1]);
    if (unitId === null) {
      return fail("E_ARGS");
    }
    const unit = findUnit(state, unitId);
    if (unit === undefined) {
      return fail("E_NOID");
    }
    return unitLine(unit);
  }
  if (mode === "sector") {
    if (args.length !== 2) {
      return fail("E_ARGS");
    }
    const sector = parseSector(args[1]);
    if (sector === null) {
      return fail("E_ARGS");
    }
    const units = sectorUnits(state, sector);
    const troops = units.reduce((sum, unit) => sum + unit.troops, 0);
    return "SECTOR " + sector + " " + terrainOf(sector) + " " + units.length + " " +
      troops + " " + armyPower(state, sector);
  }
  if (mode === "kind") {
    if (args.length !== 2) {
      return fail("E_ARGS");
    }
    const kind = parseKind(args[1]);
    if (kind === null) {
      return fail("E_ARGS");
    }
    const units = activeUnits(state).filter((unit) => unit.kind === kind);
    const troops = units.reduce((sum, unit) => sum + unit.troops, 0);
    let power = 0;
    for (const unit of units) {
      power += unitPower(unit);
    }
    return "KIND " + kind + " " + units.length + " " + troops + " " + power;
  }
  return fail("E_ARGS");
}

module.exports = { unitLine, runQuery };
