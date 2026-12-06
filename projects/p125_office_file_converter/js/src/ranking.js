"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function compareRank(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.bytes !== b.bytes) {
    return a.bytes - b.bytes;
  }
  return storeModule.byId(a.id, b.id);
}

function topPending(store, limit) {
  const pool = store.pending();
  pool.sort(compareRank);
  return pool.slice(0, limit);
}

function rankEntries(store, limit) {
  const entries = [];
  const picked = topPending(store, limit);
  let slot = 1;
  for (let index = 0; index < picked.length; index += 1) {
    entries.push({ slot: slot, job: picked[index] });
    slot += 1;
  }
  return entries;
}

function renderEntry(slot, job) {
  return "R " + slot + " " + job.id + " " + job.priority + " " + job.bytes;
}

function cmdRank(store, args) {
  parser.expectArgs(args, 1);
  const limit = parser.parseInteger(args[0], 1, 50);
  const entries = rankEntries(store, limit);
  const lines = ["RANK " + entries.length];
  for (let index = 0; index < entries.length; index += 1) {
    lines.push(renderEntry(entries[index].slot, entries[index].job));
  }
  return lines;
}

module.exports = { compareRank, topPending, rankEntries, renderEntry, cmdRank };
