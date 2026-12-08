"use strict";
// Integer-only statistical rollups and canonical report formatting.

const { GARRISON, MARCHING, FORTIFIED, ENGAGED } = require("./domain");

function sortedPowers(registry) {
  const values = registry.all().map((unit) => unit.power);
  values.sort((left, right) => left - right);
  return values;
}

function medianValue(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return values[Math.floor(n / 2)];
  }
  return Math.floor((values[n / 2 - 1] + values[n / 2]) / 2);
}

function percentileValue(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * percent) / 100);
  return values[index];
}

function evaluateMetrics(world, registry) {
  const values = sortedPowers(registry);
  const n = values.length;
  const total = registry.totalPower();
  const counts = registry.statusCounts();
  return {
    units: n,
    powerTotal: total,
    powerMean: n > 0 ? Math.floor(total / n) : 0,
    powerMedian: medianValue(values),
    powerP90: percentileValue(values, 90),
    powerMax: n > 0 ? values[n - 1] : 0,
    upkeepTotal: registry.totalUpkeep(),
    supplyLeft: world.supply - registry.totalUpkeep(),
    tick: world.tick,
    garrison: counts[GARRISON],
    marching: counts[MARCHING],
    fortified: counts[FORTIFIED],
    engaged: counts[ENGAGED],
  };
}

function renderReport(world, registry) {
  const data = evaluateMetrics(world, registry);
  return `OK REPORT units=${data.units} power_total=${data.powerTotal} ` +
    `power_mean=${data.powerMean} power_median=${data.powerMedian} ` +
    `power_p90=${data.powerP90} power_max=${data.powerMax} ` +
    `upkeep_total=${data.upkeepTotal} supply_left=${data.supplyLeft} ` +
    `tick=${data.tick} garrison=${data.garrison} marching=${data.marching} ` +
    `fortified=${data.fortified} engaged=${data.engaged}`;
}

module.exports = { sortedPowers, medianValue, percentileValue, evaluateMetrics, renderReport };
