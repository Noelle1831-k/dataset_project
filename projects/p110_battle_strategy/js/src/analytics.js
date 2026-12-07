"use strict";

const store = require("./store");

function insertionSorted(values) {
  const data = values.slice();
  let i = 1;
  while (i < data.length) {
    const key = data[i];
    let j = i - 1;
    while (j >= 0 && data[j] > key) {
      data[j + 1] = data[j];
      j -= 1;
    }
    data[j + 1] = key;
    i += 1;
  }
  return data;
}

function medianPower(units) {
  const total = units.length;
  if (total === 0) {
    return 0;
  }
  const powers = insertionSorted(units.map((unit) => unit.power));
  const mid = Math.floor(total / 2);
  if (total % 2 === 1) {
    return powers[mid];
  }
  return Math.floor((powers[mid - 1] + powers[mid]) / 2);
}

function topSector(world) {
  let best = 0;
  let bestCount = 0;
  let sector = 1;
  while (sector <= world.sectors) {
    let count = 0;
    for (const unit of world.units) {
      if (unit.sector === sector) {
        count += 1;
      }
    }
    if (count > bestCount) {
      bestCount = count;
      best = sector;
    }
    sector += 1;
  }
  return best;
}

function stats(world, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const total = world.units.length;
  const active = store.countStatus(world, store.ACTIVE);
  const defeated = store.countStatus(world, store.DEFEATED);
  let powerTotal = 0;
  for (const unit of world.units) {
    powerTotal += unit.power;
  }
  const mean = total > 0 ? Math.floor(powerTotal / total) : 0;
  const median = medianPower(world.units);
  const used = store.distinctSectors(world);
  const line = "STATS units=" + total + " active=" + active +
    " defeated=" + defeated + " power_total=" + powerTotal +
    " power_mean=" + mean + " power_median=" + median +
    " supply_used=" + (world.supplyTotal - world.supplyLeft) +
    " supply_left=" + world.supplyLeft + " sectors_used=" + used +
    " top_sector=" + topSector(world);
  return [line];
}

module.exports = { insertionSorted, medianPower, topSector, stats };
