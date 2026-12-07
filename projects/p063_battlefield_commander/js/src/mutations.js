"use strict";

const { parseId, parseInteger, parseKind, parseSector, fail } = require("./parser");
const { findUnit, newState, sectorUnits, armyPower, idiv } = require("./store");
const { pushSnapshot } = require("./history");

function initGame(state, args) {
  if (args.length !== 3) {
    return fail("E_ARGS");
  }
  const gold = parseInteger(args[0], 0, 1000000);
  const supply = parseInteger(args[1], 0, 1000000);
  const morale = parseInteger(args[2], 0, 100);
  if (gold === null || supply === null || morale === null) {
    return fail("E_ARGS");
  }
  const fresh = newState();
  fresh.initialized = true;
  fresh.gold = gold;
  fresh.supply = supply;
  fresh.morale = morale;
  for (const key of Object.keys(state)) {
    delete state[key];
  }
  Object.assign(state, fresh);
  return "OK INIT " + gold + " " + supply + " " + morale;
}

function recruit(state, args) {
  if (!state.initialized) {
    return fail("E_STATE");
  }
  if (args.length !== 6) {
    return fail("E_ARGS");
  }
  const unitId = parseId(args[0]);
  const kind = parseKind(args[1]);
  const attack = parseInteger(args[2], 1, 100);
  const defense = parseInteger(args[3], 1, 100);
  const troops = parseInteger(args[4], 1, 10000);
  const sector = parseSector(args[5]);
  if (unitId === null || kind === null || attack === null ||
      defense === null || troops === null || sector === null) {
    return fail("E_ARGS");
  }
  if (findUnit(state, unitId) !== undefined) {
    return fail("E_DUP");
  }
  const goldCost = 50 + attack * 4 + defense * 3 + idiv(troops, 10);
  const supplyCost = 20 + idiv(troops, 20);
  if (state.gold < goldCost) {
    return fail("E_GOLD");
  }
  if (state.supply < supplyCost) {
    return fail("E_SUPPLY");
  }
  pushSnapshot(state);
  state.gold -= goldCost;
  state.supply -= supplyCost;
  state.turn += 1;
  state.units[unitId] = {
    id: unitId, kind: kind, attack: attack, defense: defense,
    troops: troops, sector: sector, active: true
  };
  return "OK RECRUIT " + unitId + " " + goldCost + " " + supplyCost + " " +
    state.gold + " " + state.supply;
}

function moveUnit(state, args) {
  if (!state.initialized) {
    return fail("E_STATE");
  }
  if (args.length !== 2) {
    return fail("E_ARGS");
  }
  const unitId = parseId(args[0]);
  const sector = parseSector(args[1]);
  if (unitId === null || sector === null) {
    return fail("E_ARGS");
  }
  const unit = findUnit(state, unitId);
  if (unit === undefined) {
    return fail("E_NOID");
  }
  if (!unit.active || unit.troops <= 0) {
    return fail("E_INACTIVE");
  }
  const oldSector = unit.sector;
  const distance = Math.abs(sector - oldSector);
  if (distance === 0) {
    return "OK MOVE " + unitId + " " + sector + " 0";
  }
  const cost = distance * (1 + idiv(unit.troops, 500));
  if (state.supply < cost) {
    return fail("E_SUPPLY");
  }
  pushSnapshot(state);
  state.supply -= cost;
  state.turn += 1;
  unit.sector = sector;
  return "OK MOVE " + unitId + " " + sector + " " + cost + " " + state.supply;
}

function distributeLosses(state, sector, lossTotal) {
  const units = sectorUnits(state, sector).slice();
  units.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const total = units.reduce((sum, unit) => sum + unit.troops, 0);
  const losses = [];
  let allocated = 0;
  for (const unit of units) {
    const share = idiv(lossTotal * unit.troops, total);
    losses.push(share);
    allocated += share;
  }
  let remainder = lossTotal - allocated;
  let index = 0;
  while (remainder > 0) {
    const pos = index % units.length;
    if (losses[pos] < units[pos].troops) {
      losses[pos] += 1;
      remainder -= 1;
    }
    index += 1;
  }
  for (let pos = 0; pos < units.length; pos += 1) {
    const unit = units[pos];
    unit.troops -= losses[pos];
    if (unit.troops <= 0) {
      unit.troops = 0;
      unit.active = false;
    }
  }
  return losses.reduce((sum, value) => sum + value, 0);
}

function engage(state, args) {
  if (!state.initialized) {
    return fail("E_STATE");
  }
  if (args.length !== 2) {
    return fail("E_ARGS");
  }
  const sector = parseSector(args[0]);
  const enemy = parseInteger(args[1], 1, 1000000000);
  if (sector === null || enemy === null) {
    return fail("E_ARGS");
  }
  const units = sectorUnits(state, sector);
  if (units.length === 0) {
    return fail("E_NOARMY");
  }
  const power = armyPower(state, sector);
  const sectorTroops = units.reduce((sum, unit) => sum + unit.troops, 0);
  pushSnapshot(state);
  state.battles += 1;
  if (power >= enemy) {
    let lossTotal = idiv(enemy * 100, power + 100);
    if (lossTotal > sectorTroops) {
      lossTotal = sectorTroops;
    }
    const actual = distributeLosses(state, sector, lossTotal);
    const rewardGold = idiv(enemy, 3) + 10;
    const rewardSupply = idiv(enemy, 5) + 5;
    state.gold += rewardGold;
    state.supply += rewardSupply;
    state.morale += 6;
    if (state.morale > 100) {
      state.morale = 100;
    }
    state.wins += 1;
    state.turn += 1;
    return "RESULT VICTORY " + sector + " " + power + " " + enemy + " " +
      actual + " " + state.gold + " " + state.supply + " " + state.morale;
  }
  const gap = enemy - power;
  let lossTotal = idiv(sectorTroops * (gap + enemy), enemy * 4 + 1);
  if (lossTotal > sectorTroops) {
    lossTotal = sectorTroops;
  }
  const actual = distributeLosses(state, sector, lossTotal);
  state.morale -= 8;
  if (state.morale < 0) {
    state.morale = 0;
  }
  state.losses += 1;
  state.turn += 1;
  return "RESULT DEFEAT " + sector + " " + power + " " + enemy + " " +
    actual + " " + state.gold + " " + state.supply + " " + state.morale;
}

module.exports = { initGame, recruit, moveUnit, engage };
