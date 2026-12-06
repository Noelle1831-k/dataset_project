"use strict";

const { arity } = require("./parser");

function medianMinutes(store) {
  const values = [];
  const ids = store.sortedIds();
  for (let i = 0; i < ids.length; i += 1) {
    values.push(store.exercises[ids[i]].minutes);
  }
  values.sort((a, b) => a - b);
  if (values.length === 0) {
    return 0;
  }
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function topMuscle(store) {
  const counts = {};
  const ids = store.sortedIds();
  for (let i = 0; i < ids.length; i += 1) {
    const muscle = store.exercises[ids[i]].muscle;
    const seen = counts[muscle] === undefined ? 0 : counts[muscle];
    counts[muscle] = seen + 1;
  }
  const names = Object.keys(counts);
  names.sort();
  let best = null;
  let bestCount = 0;
  for (let i = 0; i < names.length; i += 1) {
    if (counts[names[i]] > bestCount) {
      best = names[i];
      bestCount = counts[names[i]];
    }
  }
  return best;
}

function logTotals(store) {
  let totalKcal = 0;
  const days = {};
  let dayCount = 0;
  let i = 0;
  while (i < store.logs.length) {
    const log = store.logs[i];
    if (store.get(log.exid) !== null) {
      totalKcal += log.kcal;
      if (days[log.day] === undefined) {
        days[log.day] = true;
        dayCount += 1;
      }
    }
    i += 1;
  }
  return { kcal: totalKcal, days: dayCount };
}

function statsCommand(store, tokens) {
  if (!arity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const ids = store.sortedIds();
  const count = ids.length;
  let totalMinutes = 0;
  let totalIntensity = 0;
  for (let i = 0; i < count; i += 1) {
    totalMinutes += store.exercises[ids[i]].minutes;
    totalIntensity += store.exercises[ids[i]].intensity;
  }
  let avgIntensity = 0;
  if (count > 0) {
    avgIntensity = Math.floor(totalIntensity / count);
  }
  const totals = logTotals(store);
  let top = topMuscle(store);
  if (top === null) {
    top = "-";
  }
  return [
    "STATS",
    "exercises " + String(count),
    "capacity_minutes " + String(totalMinutes),
    "avg_intensity " + String(avgIntensity),
    "logged_kcal " + String(totals.kcal),
    "logged_days " + String(totals.days),
    "median_minutes " + String(medianMinutes(store)),
    "top_muscle " + top
  ];
}

module.exports = { medianMinutes, topMuscle, logTotals, statsCommand };
