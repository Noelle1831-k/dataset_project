"use strict";

function health(store, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const tally = store.counts();
  const rows = store.active();
  const total = store.size();
  let totalObs = 0;
  const keys = store.orderedIds();
  for (let i = 0; i < keys.length; i += 1) {
    totalObs += store.items[keys[i]].obs;
  }
  const active = rows.length;
  let avgRisk = 0;
  let maxRisk = 0;
  if (active > 0) {
    let riskSum = 0;
    for (let i = 0; i < rows.length; i += 1) {
      riskSum += rows[i].risk;
      if (rows[i].risk > maxRisk) {
        maxRisk = rows[i].risk;
      }
    }
    avgRisk = Math.floor(riskSum / active);
  }
  let score = 100 - avgRisk - 2 * tally.quarantined;
  if (score < 0) {
    score = 0;
  }
  return ["OK HEALTH " + total + " " + tally.open + " " + tally.quarantined +
    " " + tally.removed + " " + totalObs + " " + avgRisk + " " + maxRisk +
    " " + score];
}

module.exports = { health };
