"use strict";

const { rankUnits, sortValue } = require("./search");

function aggregate(units) {
  const hpValues = units.map((unit) => unit.hp).sort((left, right) => left - right);
  const count = hpValues.length;
  if (count === 0) return { units: 0, hpTotal: 0, hpMean: 0, hpMedian: 0, hpP90: 0, energyMean: 0 };
  const total = hpValues.reduce((acc, value) => acc + value, 0);
  const median = count % 2 === 0
    ? Math.floor((hpValues[count / 2 - 1] + hpValues[count / 2]) / 2)
    : hpValues[Math.floor(count / 2)];
  const p90 = hpValues[Math.floor((count - 1) * 9 / 10)];
  const energyMean = Math.floor(units.reduce((acc, unit) => acc + unit.energy, 0) / count);
  return { units: count, hpTotal: total, hpMean: Math.floor(total / count), hpMedian: median, hpP90: p90, energyMean };
}

function renderReport(units, field = "hp", top = 20) {
  const stats = aggregate(units);
  const lines = [
    `REPORT units=${stats.units} hp_total=${stats.hpTotal} hp_mean=${stats.hpMean} hp_median=${stats.hpMedian} hp_p90=${stats.hpP90} energy_mean=${stats.energyMean}`
  ];
  const ordered = rankUnits(units, field, Math.min(top, units.length || 1));
  ordered.forEach((unit, index) => {
    lines.push(`RANK n=${index + 1} id=${unit.uid} side=${unit.side} role=${unit.role} sort=${field} value=${sortValue(unit, field)} hp=${unit.hp} energy=${unit.energy}`);
  });
  return lines;
}

module.exports = { aggregate, renderReport };
