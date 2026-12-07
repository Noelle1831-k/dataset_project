"use strict";

const { filteredUnits } = require("./query");

const ROLE_BONUS = { TANK: 10, DPS: 25, SUPPORT: 20 };

function unitScore(unit) {
  const bonus = ROLE_BONUS[unit.role];
  return 3 * unit.power + 2 * unit.armor + Math.floor(unit.hp / 10) + bonus;
}

function rankUnits(state, limit, role, minPower) {
  const units = filteredUnits(state, role, minPower);
  units.sort((a, b) => {
    const scoreA = unitScore(a);
    const scoreB = unitScore(b);
    if (scoreA !== scoreB) {
      return scoreB - scoreA;
    }
    return a.uid - b.uid;
  });
  const rows = [];
  for (let i = 0; i < units.length; i += 1) {
    if (i >= limit) {
      break;
    }
    rows.push(units[i]);
  }
  return rows;
}

function rankRows(state, limit, role, minPower) {
  const units = rankUnits(state, limit, role, minPower);
  const rows = [];
  for (let i = 0; i < units.length; i += 1) {
    const unit = units[i];
    rows.push([i + 1, unit.uid, unit.role, unitScore(unit)]);
  }
  return rows;
}

module.exports = { ROLE_BONUS, unitScore, rankUnits, rankRows };
