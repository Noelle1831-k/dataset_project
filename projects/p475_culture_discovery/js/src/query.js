"use strict";

const storeModule = require("./store");

function matches(entry, region, kind, minQuality) {
  if (region !== "*" && entry.region !== region) {
    return false;
  }
  if (kind !== "*" && entry.kind !== kind) {
    return false;
  }
  return entry.quality >= minQuality;
}

function compareForList(left, right) {
  if (left.quality !== right.quality) {
    return left.quality > right.quality ? -1 : 1;
  }
  if (left.popularity !== right.popularity) {
    return left.popularity > right.popularity ? -1 : 1;
  }
  if (left.visits !== right.visits) {
    return left.visits > right.visits ? -1 : 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function selectEntries(store, region, kind, minQuality, limit) {
  const chosen = [];
  for (const entry of storeModule.allEntries(store)) {
    if (matches(entry, region, kind, minQuality)) {
      chosen.push(entry);
    }
  }
  chosen.sort(compareForList);
  return chosen.slice(0, limit);
}

function scoreEntry(entry) {
  return entry.quality * 100 + entry.popularity;
}

function listingRow(entry) {
  const score = scoreEntry(entry);
  return entry.id + " " + entry.title + " " + entry.region + " " +
    entry.kind + " " + entry.quality + " " + entry.popularity + " " +
    entry.visits + " " + score;
}

module.exports = {
  matches, compareForList, selectEntries, scoreEntry, listingRow,
};
