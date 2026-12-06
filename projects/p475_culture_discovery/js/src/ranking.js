"use strict";

const query = require("./query");

function rankKey(entry) {
  return [
    -query.scoreEntry(entry), -entry.quality, -entry.popularity,
    -entry.visits, entry.id,
  ];
}

function compareRank(left, right) {
  const a = rankKey(left);
  const b = rankKey(right);
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] < b[i]) {
      return -1;
    }
    if (a[i] > b[i]) {
      return 1;
    }
  }
  return 0;
}

function rankEntries(store, limit, region, kind) {
  const candidates = [];
  for (const entry of store.items.values()) {
    if (query.matches(entry, region, kind, 0)) {
      candidates.push(entry);
    }
  }
  candidates.sort(compareRank);
  return candidates.slice(0, limit);
}

function rankRow(position, entry) {
  return position + " " + entry.id + " " + entry.title + " " +
    entry.region + " " + entry.kind + " " + query.scoreEntry(entry);
}

function orderedRank(store, limit, region, kind) {
  const selected = [];
  const entries = rankEntries(store, limit, region, kind);
  for (let i = 0; i < entries.length; i += 1) {
    selected.push(rankRow(i + 1, entries[i]));
  }
  return selected;
}

module.exports = { rankKey, compareRank, rankEntries, rankRow, orderedRank };
