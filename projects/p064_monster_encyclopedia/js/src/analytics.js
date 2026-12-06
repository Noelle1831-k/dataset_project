"use strict";

const P = require("./parser");
const S = require("./store");

function scope(state, args) {
  if (args.length > 1) {
    return { rows: null, code: "ARG" };
  }
  if (args.length === 0) {
    return { rows: state.items, code: null };
  }
  const family = args[0];
  if (!P.isWord(family, P.FAMILY_MAX)) {
    return { rows: null, code: "ARG" };
  }
  const rows = [];
  let index = 0;
  while (index < state.items.length) {
    const mon = state.items[index];
    if (mon.family === family) {
      rows.push(mon);
    }
    index += 1;
  }
  return { rows: rows, code: null };
}

function topFamily(rows) {
  const counts = new Map();
  for (let index = 0; index < rows.length; index += 1) {
    const family = rows[index].family;
    const prior = counts.get(family);
    counts.set(family, prior === undefined ? 1 : prior + 1);
  }
  const names = [];
  counts.forEach((value, key) => {
    names.push(key);
  });
  names.sort();
  let best = "NONE";
  let bestCount = 0;
  for (let index = 0; index < names.length; index += 1) {
    const family = names[index];
    const total = counts.get(family);
    if (total > bestCount) {
      best = family;
      bestCount = total;
    }
  }
  return best;
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function stats(state, args) {
  const picked = scope(state, args);
  if (picked.code !== null) {
    return { code: "ERR", payload: picked.code };
  }
  const rows = picked.rows;
  const total = rows.length;
  let defeated = 0;
  let rewardTotal = 0;
  const threats = [];
  for (let index = 0; index < total; index += 1) {
    const mon = rows[index];
    if (mon.defeated) {
      defeated += 1;
      rewardTotal += mon.reward;
    }
    threats.push(S.threatScore(mon));
  }
  if (total === 0) {
    return { code: "OK", payload: "STATS 0 0 0 0 0 0 0 NONE" };
  }
  threats.sort((left, right) => left - right);
  let sum = 0;
  for (let index = 0; index < threats.length; index += 1) {
    sum += threats[index];
  }
  const mean = Math.floor(sum / total);
  const text = "STATS " + total + " " + defeated + " " + rewardTotal + " " +
    mean + " " + median(threats) + " " + threats[total - 1] + " " +
    threats[0] + " " + topFamily(rows);
  return { code: "OK", payload: text };
}

module.exports = {
  scope: scope,
  topFamily: topFamily,
  median: median,
  stats: stats,
};
