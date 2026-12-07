"use strict";

const query = require("./query");

function orderKey(entry) {
  return [-entry.net, entry.name];
}

function compareEntries(left, right) {
  if (left.net !== right.net) {
    return right.net - left.net;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function sortedEntries(state) {
  const entries = query.rankedEntries(state);
  entries.sort(compareEntries);
  return entries;
}

function formatEntry(pos, entry) {
  return "RANK " + pos + " " + entry.name + " " + entry.net + " " + entry.plates;
}

function rankDishes(state, k) {
  const entries = sortedEntries(state);
  const limit = k < entries.length ? k : entries.length;
  const lines = [];
  let pos = 1;
  while (pos <= limit) {
    lines.push(formatEntry(pos, entries[pos - 1]));
    pos += 1;
  }
  if (lines.length === 0) {
    return "EMPTY";
  }
  return lines.join("\n");
}

module.exports = { orderKey, compareEntries, sortedEntries, formatEntry, rankDishes };
