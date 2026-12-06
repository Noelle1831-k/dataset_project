"use strict";

const { arity, inRange, parseIntStrict } = require("./parser");

const METRICS = ["cal", "intensity", "minutes"];

function goalScore(goal, ex) {
  if (goal === "loss") {
    return ex.cal * 2 + ex.minutes - ex.intensity * 3;
  }
  if (goal === "gain") {
    return ex.intensity * 4 + ex.sets * 2 + ex.cal;
  }
  if (goal === "endurance") {
    return ex.minutes * 2 + ex.sets * 5;
  }
  return ex.intensity * 2 + ex.minutes;
}

function metricValue(ex, metric) {
  if (metric === "cal") {
    return ex.cal;
  }
  if (metric === "intensity") {
    return ex.intensity;
  }
  return ex.minutes;
}

function rankExercises(store, tokens) {
  if (!arity(tokens, 3)) {
    return ["ERR ARG"];
  }
  const metric = tokens[1];
  if (METRICS.indexOf(metric) < 0) {
    return ["ERR ARG"];
  }
  const k = parseIntStrict(tokens[2]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (!inRange(k, 1, 20)) {
    return ["ERR RANGE"];
  }
  const pool = store.sortedIds().map((exid) => store.exercises[exid]);
  pool.sort((a, b) => {
    const va = metricValue(a, metric);
    const vb = metricValue(b, metric);
    if (va !== vb) {
      return vb - va;
    }
    if (a.exid < b.exid) {
      return -1;
    }
    return a.exid > b.exid ? 1 : 0;
  });
  const take = Math.min(k, pool.length);
  const lines = ["RANK " + String(take)];
  let index = 0;
  while (index < take) {
    const ex = pool[index];
    lines.push(ex.exid + " " + String(metricValue(ex, metric)));
    index += 1;
  }
  return lines;
}

function rankPool(store) {
  const pool = store.eligible();
  pool.sort((a, b) => {
    const va = goalScore(store.goal, a);
    const vb = goalScore(store.goal, b);
    if (va !== vb) {
      return vb - va;
    }
    if (a.exid < b.exid) {
      return -1;
    }
    return a.exid > b.exid ? 1 : 0;
  });
  return pool;
}

function buildPlan(store, tokens) {
  if (!arity(tokens, 2)) {
    return ["ERR ARG"];
  }
  const n = parseIntStrict(tokens[1]);
  if (n === null) {
    return ["ERR ARG"];
  }
  if (!inRange(n, 1, 12)) {
    return ["ERR RANGE"];
  }
  if (store.goal === null) {
    return ["ERR NOGOAL"];
  }
  const pool = store.eligible();
  if (pool.length === 0) {
    return ["ERR NOPOOL"];
  }
  const ranked = rankPool(store);
  const chosen = [];
  const used = {};
  let i = 0;
  while (i < ranked.length) {
    if (chosen.length >= n) {
      break;
    }
    const ex = ranked[i];
    i += 1;
    if (used[ex.muscle] === true) {
      continue;
    }
    used[ex.muscle] = true;
    chosen.push(ex);
  }
  for (let j = 0; j < ranked.length; j += 1) {
    if (chosen.length >= n) {
      break;
    }
    const ex = ranked[j];
    if (chosen.indexOf(ex) >= 0) {
      continue;
    }
    chosen.push(ex);
  }
  const lines = ["PLAN " + String(chosen.length)];
  let totalMinutes = 0;
  let totalKcal = 0;
  for (let j = 0; j < chosen.length; j += 1) {
    const ex = chosen[j];
    const score = goalScore(store.goal, ex);
    lines.push(ex.exid + " " + ex.name + " " + ex.muscle + " " + String(ex.intensity)
      + " " + String(ex.minutes) + " " + String(score));
    totalMinutes += ex.minutes;
    totalKcal += Math.floor((ex.cal * ex.minutes) / 30);
  }
  lines.push("TOTAL " + String(totalMinutes) + " " + String(totalKcal));
  return lines;
}

module.exports = {
  METRICS, goalScore, metricValue, rankExercises, rankPool, buildPlan
};
