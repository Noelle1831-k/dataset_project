"use strict";

const parser = require("./parser");
const query = require("./query");

const TOP_LIMIT = 5;

function comesBefore(left, right) {
  if (left[0] !== right[0]) {
    return left[0] < right[0];
  }
  return left[1] < right[1];
}

function rankEntries(entries) {
  const ranked = [];
  for (let i = 0; i < entries.length; i += 1) {
    const entry = entries[i];
    let slot = ranked.length;
    while (slot > 0 && comesBefore(entry, ranked[slot - 1])) {
      slot -= 1;
    }
    ranked.splice(slot, 0, entry);
  }
  return ranked;
}

function topK(ranked, limit) {
  const picked = [];
  for (let i = 0; i < ranked.length; i += 1) {
    if (i >= limit) {
      break;
    }
    picked.push([i + 1, ranked[i]]);
  }
  return picked;
}

function cmdBest(store, stack, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const tid = parser.parseIdArg(tokens, 1);
  if (tid.error !== null) {
    return [tid.error];
  }
  if (store.findTrack(tid.id) === null) {
    return ["ERR NO_TRACK"];
  }
  const entries = query.trackEntries(store, tid.id);
  const ranked = rankEntries(entries);
  const lines = ["BEST " + tid.id + " " + ranked.length];
  const rows = topK(ranked, TOP_LIMIT);
  for (let i = 0; i < rows.length; i += 1) {
    const place = rows[i][0];
    const entry = rows[i][1];
    lines.push("R " + place + " " + entry[1] + " " + entry[0]);
  }
  return lines;
}

module.exports = { TOP_LIMIT, comesBefore, rankEntries, topK, cmdBest };
