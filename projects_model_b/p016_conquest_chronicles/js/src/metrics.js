"use strict";

const { scoreProvince } = require("./domain");

function lowerMedian(values) {
  return values[Math.floor((values.length - 1) / 2)];
}

function p90Value(values) {
  return values[Math.floor(((values.length - 1) * 9) / 10)];
}

function evaluateMetrics(registry, ranked) {
  const values = registry.ordered()
    .map((province) => province.garrison)
    .sort((left, right) => left - right);
  const totals = registry.totals();
  const count = values.length;
  const mean = count === 0 ? 0 : Math.floor(totals.garrison / count);
  const median = count === 0 ? 0 : lowerMedian(values);
  const p90 = count === 0 ? 0 : p90Value(values);
  const lines = [
    `TOTAL ${count}`,
    `SUM garrison=${totals.garrison} resource=${totals.resource} ` +
      `tech=${totals.tech}`,
    `MEAN garrison=${mean}`,
    `MEDIAN garrison=${median}`,
    `P90 garrison=${p90}`,
  ];
  const rollup = registry.ownerRollup();
  const owners = [0, 1, 2].filter((owner) => rollup[owner][0] > 0);
  lines.push(`OWNERS ${owners.length}`);
  for (const owner of owners) {
    lines.push(`OWNER ${owner} ${rollup[owner][0]} ${rollup[owner][1]}`);
  }
  ranked.forEach((province, index) => {
    lines.push(`TOP ${index + 1} ${province.pid} ${scoreProvince(province)}`);
  });
  return lines;
}

module.exports = { lowerMedian, p90Value, evaluateMetrics };
