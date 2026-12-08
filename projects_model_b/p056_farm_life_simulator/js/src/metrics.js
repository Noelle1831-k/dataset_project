"use strict";

const domain = require("./domain");

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size % 2 === 1) {
    return ordered[(size - 1) / 2];
  }
  return Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
}

function topItem(inventory) {
  const names = Object.keys(inventory).sort();
  let best = "-";
  let bestQty = -1;
  for (const name of names) {
    if (inventory[name] > bestQty) {
      best = name;
      bestQty = inventory[name];
    }
  }
  return best;
}

function evaluateMetrics(registry) {
  const season = domain.seasonOf(registry.tick);
  const weather = domain.weatherOf(registry.tick);
  const planted = registry.planted();
  const stocked = registry.stocked();
  const progress = planted.map((plot) => plot.progress);
  let ready = 0;
  for (const plot of planted) {
    if (plot.progress >= domain.CROP_TABLE[plot.crop].need) {
      ready += 1;
    }
  }
  const items = Object.keys(registry.inventory).filter((name) => registry.inventory[name] > 0).sort();
  let qtyTotal = 0;
  for (const name of Object.keys(registry.inventory)) {
    qtyTotal += registry.inventory[name];
  }
  const maxProgress = progress.length > 0 ? Math.max(...progress) : 0;
  return [
    `REPORT tick=${registry.tick} season=${season.name} weather=${weather.name} cash=${registry.cash}`,
    `STAT plots=${registry.plotCount} planted=${planted.length} ready=${ready} mean=${meanOf(progress)} median=${medianOf(progress)} max=${maxProgress}`,
    `STAT pens=${registry.penCount} stocked=${stocked.length} starved=${registry.starvedTotal()} produced=${registry.producedTotal()}`,
    `STAT items=${items.length} qty=${qtyTotal} value=${registry.inventoryValue(registry.tick)} top=${topItem(registry.inventory)}`,
    "END",
  ];
}

module.exports = { meanOf, medianOf, topItem, evaluateMetrics };
