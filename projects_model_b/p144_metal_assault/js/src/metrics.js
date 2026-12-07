"use strict";

const { ACTIVE } = require("./domain");
const { selectTop } = require("./search");

function meanFloor(total, count) {
  return count === 0 ? 0 : Math.floor(total / count);
}

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  const rows = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(rows.length / 2);
  if (rows.length % 2 === 1) {
    return rows[middle];
  }
  return Math.floor((rows[middle - 1] + rows[middle]) / 2);
}

function summaryLine(units) {
  const total = units.length;
  const active = units.filter((unit) => unit.status === ACTIVE).length;
  const hpTotal = units.reduce((sum, unit) => sum + unit.hp, 0);
  const atkTotal = units.reduce((sum, unit) => sum + unit.atk, 0);
  return "SUMMARY count=" + total + " active=" + active +
    " kia=" + (total - active) + " hp_total=" + hpTotal +
    " atk_mean=" + meanFloor(atkTotal, total) +
    " hp_median=" + medianLower(units.map((unit) => unit.hp));
}

function reportLines(units, top) {
  const lines = [summaryLine(units)];
  const leaders = selectTop(units, top);
  for (let index = 0; index < leaders.length; index += 1) {
    const unit = leaders[index];
    lines.push("RANK rank=" + (index + 1) + " id=" + unit.eid +
      " score=" + require("./domain").unitScore(unit) + " hp=" + unit.hp +
      " atk=" + unit.atk + " role=" + unit.role);
  }
  return lines;
}

module.exports = { meanFloor, medianLower, summaryLine, reportLines };
