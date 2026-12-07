"use strict";

const { roleCounts } = require("./store");
const { rating } = require("./ranking");

function collectTotals(items) {
  let power = 0;
  let cost = 0;
  let synergy = 0;
  for (const rec of items) {
    power += rec.power;
    cost += rec.cost;
    synergy += rec.synergy;
  }
  return [power, cost, synergy];
}

function averagePower(items, total) {
  if (items.length === 0) { return 0; }
  return Math.floor(total / items.length);
}

function bestById(items) {
  let best = null;
  for (const rec of items) {
    if (best === null || rating(rec) > rating(best) ||
        (rating(rec) === rating(best) && rec.id < best.id)) {
      best = rec;
    }
  }
  return best;
}

function statsLine(store) {
  const items = store.ordered();
  const counts = roleCounts(items);
  const [power, cost, synergy] = collectTotals(items);
  const average = averagePower(items, power);
  const top = bestById(items);
  return "STATS classes=" + items.length +
    " roles=TANK:" + counts.TANK + " HEAL:" + counts.HEAL +
    " DPS:" + counts.DPS + " SUPPORT:" + counts.SUPPORT +
    " power=" + power + " cost=" + cost + " synergy=" + synergy +
    " avg_power=" + average + " top=" + (top === null ? "NONE" : top.id);
}

module.exports = { collectTotals, averagePower, bestById, statsLine };
