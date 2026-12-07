"use strict";

function compareRank(a, b) {
  if (a.risk !== b.risk) {
    return b.risk - a.risk;
  }
  if (a.sev !== b.sev) {
    return b.sev - a.sev;
  }
  return a.iid - b.iid;
}

function rankedItems(store) {
  const ranked = [];
  for (const item of store.items) {
    ranked.push(item);
  }
  ranked.sort(compareRank);
  return ranked;
}

function cmdTop(store, k) {
  const ranked = rankedItems(store);
  const limit = Math.min(k, ranked.length);
  const lines = ["OK " + limit];
  for (let pos = 0; pos < limit; pos += 1) {
    const item = ranked[pos];
    lines.push("RANK " + (pos + 1) + " " + item.iid + " " + item.sev + " " + item.risk);
  }
  return lines;
}

function rankPosition(store, iid) {
  const ranked = rankedItems(store);
  for (let pos = 0; pos < ranked.length; pos += 1) {
    if (ranked[pos].iid === iid) {
      return pos + 1;
    }
  }
  return -1;
}

module.exports = { compareRank, rankedItems, cmdTop, rankPosition };
