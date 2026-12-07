"use strict";

const SECTOR_COUNT = 10;

function median_value(values) {
  if (values.length === 0) {
    return 0;
  }
  const size = values.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function mean_value(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function busiest_sector(state) {
  const counts = [];
  for (let sector = 0; sector < SECTOR_COUNT; sector += 1) {
    counts.push(0);
  }
  for (const sid of state.ordered_ids()) {
    const ship = state.find(sid);
    if (ship === null) {
      continue;
    }
    counts[ship.sector] += 1;
  }
  let best = -1;
  let bestCount = 0;
  for (let sector = 0; sector < SECTOR_COUNT; sector += 1) {
    if (counts[sector] > bestCount) {
      bestCount = counts[sector];
      best = sector;
    }
  }
  return best;
}

function collect_powers(state) {
  const powers = [];
  for (const sid of state.ordered_ids()) {
    const ship = state.find(sid);
    if (ship === null) {
      continue;
    }
    powers.push(ship.power);
  }
  powers.sort((a, b) => a - b);
  return powers;
}

function cmd_stats(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const powers = collect_powers(state);
  let hullTotal = 0;
  for (const sid of state.ordered_ids()) {
    hullTotal += state.find(sid).hull;
  }
  let powerTotal = 0;
  for (const value of powers) {
    powerTotal += value;
  }
  const line = `OK STATS ships=${powers.length} credits=${state.credits} fuel=${state.fuel} ` +
    `power_total=${powerTotal} hull_total=${hullTotal} mean_power=${mean_value(powers)} ` +
    `median_power=${median_value(powers)} top_sector=${busiest_sector(state)} ` +
    `destroyed=${state.destroyed}`;
  return [line];
}

module.exports = {
  SECTOR_COUNT,
  median_value,
  mean_value,
  busiest_sector,
  collect_powers,
  cmd_stats,
};
