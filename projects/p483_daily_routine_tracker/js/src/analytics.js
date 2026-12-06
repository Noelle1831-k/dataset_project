"use strict";

function aggregate(store) {
  const records = store.sortedById();
  const count = records.length;
  if (count === 0) {
    return { count: 0, totalMin: 0, mean: 0, ok: 0, skip: 0, bestStreak: 0, bestId: "-" };
  }
  let totalMin = 0;
  let completions = 0;
  let skips = 0;
  let bestStreak = -1;
  let bestId = "-";
  for (const item of records) {
    totalMin += item.duration;
    completions += item.ok;
    skips += item.skip;
    if (item.streak > bestStreak) {
      bestStreak = item.streak;
      bestId = item.rid;
    } else if (item.streak === bestStreak && item.rid < bestId) {
      bestId = item.rid;
    }
  }
  const mean = Math.floor(totalMin / count);
  return {
    count: count,
    totalMin: totalMin,
    mean: mean,
    ok: completions,
    skip: skips,
    bestStreak: bestStreak,
    bestId: bestId,
  };
}

function stats(store) {
  const agg = aggregate(store);
  return "STATS " + agg.count + " " + agg.totalMin + " " + agg.mean + " " + agg.ok +
    " " + agg.skip + " " + agg.bestStreak + " " + agg.bestId;
}

module.exports = { aggregate, stats };
