"use strict";

const { DEPLOYED, RESERVE, NO_FRONT, powerOf } = require("./domain");

function evaluateMetrics(reg) {
  const live = reg.liveUnits();
  const deployed = live.filter((unit) => unit.status === DEPLOYED);
  const reserve = live.filter((unit) => unit.status === RESERVE);
  const fronts = new Set();
  for (const unit of live) {
    if (unit.front !== NO_FRONT) {
      fronts.add(unit.front);
    }
  }
  const powers = live.map((unit) => powerOf(unit)).sort((a, b) => a - b);
  const count = powers.length;
  let total = 0;
  for (const power of powers) {
    total += power;
  }
  let mean = 0;
  let median = 0;
  let maximum = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    if (count % 2 === 1) {
      median = powers[Math.floor(count / 2)];
    } else {
      median = Math.floor((powers[count / 2 - 1] + powers[count / 2]) / 2);
    }
    maximum = powers[count - 1];
  }
  return {
    units: count,
    deployed: deployed.length,
    reserve: reserve.length,
    destroyed: reg.counters().destroyed,
    fronts: fronts.size,
    total_power: total,
    mean_power: mean,
    median_power: median,
    max_power: maximum,
  };
}

function renderStats(stats) {
  return "STATS units=" + stats.units + " deployed=" + stats.deployed
    + " reserve=" + stats.reserve + " destroyed=" + stats.destroyed
    + " fronts=" + stats.fronts + " total_power=" + stats.total_power
    + " mean_power=" + stats.mean_power + " median_power=" + stats.median_power
    + " max_power=" + stats.max_power;
}

function renderUnit(unit) {
  return "UNIT " + unit.uid + " " + unit.kind + " " + unit.strength + " "
    + unit.supply + " " + unit.front + " " + unit.status + " " + powerOf(unit);
}

function renderRank(index, unit) {
  return "RANK " + index + " " + unit.uid + " " + powerOf(unit);
}

module.exports = { evaluateMetrics, renderStats, renderUnit, renderRank };
