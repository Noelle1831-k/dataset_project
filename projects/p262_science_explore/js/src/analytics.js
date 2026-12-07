"use strict";

function stats(store, args) {
  if (args.length !== 0) {
    return ["ERR ARG"];
  }
  const count = store.items.size;
  let totalRuns = 0;
  let qualitySum = 0;
  let leader = null;
  for (const item of store.items.values()) {
    totalRuns += item.runs;
    qualitySum += item.quality;
    if (leader === null) {
      leader = item;
    } else if (item.quality > leader.quality) {
      leader = item;
    } else if (item.quality === leader.quality && item.cost < leader.cost) {
      leader = item;
    } else if (item.quality === leader.quality && item.cost === leader.cost &&
      item.id < leader.id) {
      leader = item;
    }
  }
  const mean = count > 0 ? Math.floor(qualitySum / count) : 0;
  const top = leader === null ? "-" : leader.id;
  return ["STATS count=" + count + " runs=" + totalRuns +
    " quality_sum=" + qualitySum + " avg_quality=" + mean + " top=" + top];
}

module.exports = { stats };
