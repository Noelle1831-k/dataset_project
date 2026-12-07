"use strict";

const parser = require("./parser");

function collectSpend(store) {
  const spend = new Map();
  for (const ent of store.items.values()) {
    if (ent.kind !== "exp") {
      continue;
    }
    const prev = spend.get(ent.cat);
    spend.set(ent.cat, prev === undefined ? ent.amount : prev + ent.amount);
  }
  return spend;
}

function usageBps(spent, limit) {
  if (limit <= 0) {
    return 0;
  }
  return Math.floor((spent * 10000) / limit);
}

function rankRows(store, k) {
  const spend = collectSpend(store);
  const pairs = Array.from(spend.entries());
  pairs.sort((a, b) => {
    if (a[1] !== b[1]) {
      return b[1] - a[1];
    }
    return a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0;
  });
  let total = 0;
  for (const value of spend.values()) {
    total += value;
  }
  const lines = [];
  const top = pairs.slice(0, k);
  for (let i = 0; i < top.length; i += 1) {
    const cat = top[i][0];
    const amount = top[i][1];
    const limit = store.limitOf(cat);
    lines.push((i + 1) + " " + cat + " " + amount + " " + limit + " " + usageBps(amount, limit));
  }
  lines.push("SUM " + total);
  return lines;
}

function runRank(store, toks) {
  if (toks.length !== 2) {
    return { err: "E_ARG", lines: [] };
  }
  const k = parser.parseInt(toks[1]);
  if (k === null || k < 1 || k > 100) {
    return { err: "E_ARG", lines: [] };
  }
  return { err: null, lines: rankRows(store, k) };
}

module.exports = { collectSpend, usageBps, rankRows, runRank };
