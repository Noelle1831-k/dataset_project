"use strict";

const { roleIndex } = require("./parser");

const SYNERGY = [
  [0, 6, 2, -3, 4],
  [6, 0, 3, 5, 7],
  [2, 3, 0, 4, -2],
  [-3, 5, 4, 0, 3],
  [4, 7, -2, 3, 0]
];
const COVER_BONUS = 25;
const DUP_PENALTY = 10;

function metricValue(hero, metric) {
  if (metric === "atk") {
    return hero.atk;
  }
  if (metric === "defn") {
    return hero.dfn;
  }
  if (metric === "util") {
    return hero.util;
  }
  return hero.total();
}

function popcount(mask) {
  let count = 0;
  let bits = mask;
  while (bits > 0) {
    count += bits & 1;
    bits = bits >> 1;
  }
  return count;
}

function breakdown(heroes) {
  let stats = 0;
  let mask = 0;
  const counts = [0, 0, 0, 0, 0];
  for (let i = 0; i < heroes.length; i += 1) {
    const hero = heroes[i];
    stats += hero.atk + hero.dfn + hero.util;
    const idx = roleIndex(hero.role);
    if (idx >= 0) {
      mask |= 1 << idx;
      counts[idx] += 1;
    }
  }
  let synergy = 0;
  for (let i = 0; i < heroes.length; i += 1) {
    const ri = roleIndex(heroes[i].role);
    for (let j = i + 1; j < heroes.length; j += 1) {
      const rj = roleIndex(heroes[j].role);
      if (ri >= 0 && rj >= 0) {
        synergy += SYNERGY[ri][rj];
      }
    }
  }
  let penalty = 0;
  for (let i = 0; i < counts.length; i += 1) {
    const cnt = counts[i];
    if (cnt > 1) {
      penalty += Math.floor((cnt * (cnt - 1)) / 2);
    }
  }
  const distinct = popcount(mask);
  const cover = COVER_BONUS * distinct;
  return {
    score: stats + cover + synergy - DUP_PENALTY * penalty,
    stats: stats,
    cover: cover,
    distinct: distinct,
    synergy: synergy,
    penalty: penalty
  };
}

function betterIds(candidate, current) {
  for (let i = 0; i < candidate.length; i += 1) {
    if (candidate[i] < current[i]) {
      return true;
    }
    if (candidate[i] > current[i]) {
      return false;
    }
  }
  return false;
}

function bestFormation(store, k) {
  const heroes = store.sortedHeroes();
  const n = heroes.length;
  if (n < k) {
    return null;
  }
  let best = null;
  let mask = 1;
  const limit = 1 << n;
  while (mask < limit) {
    if (popcount(mask) !== k) {
      mask += 1;
      continue;
    }
    const chosen = [];
    for (let idx = 0; idx < n; idx += 1) {
      if (mask & (1 << idx)) {
        chosen.push(heroes[idx]);
      }
    }
    const info = breakdown(chosen);
    const ids = chosen.map((hero) => hero.hid);
    if (best === null || info.score > best.info.score) {
      best = { ids: ids, info: info };
    } else if (info.score === best.info.score && betterIds(ids, best.ids)) {
      best = { ids: ids, info: info };
    }
    mask += 1;
  }
  return best;
}

module.exports = { SYNERGY, metricValue, popcount, breakdown, bestFormation };
