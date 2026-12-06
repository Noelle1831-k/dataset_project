"use strict";

const LOW_CUT = 2500;
const HIGH_CUT = 7500;

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const idx = Math.floor((ordered.length - 1) / 2);
  return ordered[idx];
}

function doStats(store, parts) {
  if (parts.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const exps = store.liveExps();
  const trials = store.liveTrials();
  let yieldSum = 0;
  let spent = 0;
  let budget = 0;
  for (const e of exps) {
    yieldSum += e.yieldSum;
    spent += e.spent;
    budget += e.budget;
  }
  const scores = [];
  let low = 0;
  let high = 0;
  for (const t of trials) {
    scores.push(t.score);
    if (t.score < LOW_CUT) {
      low += 1;
    } else if (t.score > HIGH_CUT) {
      high += 1;
    }
  }
  let avg = 0;
  if (trials.length > 0) {
    avg = Math.floor(yieldSum / trials.length);
  }
  const med = medianLower(scores);
  const out = [];
  out.push("STATS TOTAL " + exps.length + " " + trials.length + " " + yieldSum + " " + spent + " " + budget);
  out.push("STATS AVG " + avg);
  out.push("STATS MEDIAN " + med);
  out.push("STATS OUTLIERS " + low + " " + high);
  const sums = new Map();
  for (const e of exps) {
    const prev = sums.get(e.field);
    if (prev === undefined) {
      sums.set(e.field, e.yieldSum);
    } else {
      sums.set(e.field, prev + e.yieldSum);
    }
  }
  out.push("STATS FIELDS " + sums.size);
  let best = null;
  let bestSum = 0;
  const names = Array.from(sums.keys()).sort();
  for (const name of names) {
    const val = sums.get(name);
    if (best === null || val > bestSum) {
      best = name;
      bestSum = val;
    }
  }
  if (best === null) {
    out.push("STATS TOPFIELD NONE 0");
  } else {
    out.push("STATS TOPFIELD " + best + " " + bestSum);
  }
  return out;
}

module.exports = { LOW_CUT, HIGH_CUT, medianLower, doStats };
