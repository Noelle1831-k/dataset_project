"use strict";

const { parseInteger } = require("./parser");

function rankedExpenses(store) {
  const picks = [];
  for (const entry of store.items) {
    if (entry.kind === "E") {
      picks.push(entry);
    }
  }
  picks.sort((a, b) => b.cents - a.cents || a.eid - b.eid);
  return picks;
}

function handleRank(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const count = parseInteger(tokens[1]);
  if (count === null) {
    return ["ERR SYNTAX"];
  }
  if (count < 1 || count > 100) {
    return ["ERR BAD_N"];
  }
  const picks = rankedExpenses(store);
  const limit = count < picks.length ? count : picks.length;
  const lines = ["RANK " + String(limit)];
  let pos = 0;
  while (pos < limit) {
    const entry = picks[pos];
    lines.push(String(pos + 1) + " " + String(entry.eid) + " " + entry.cat
      + " " + String(entry.cents));
    pos += 1;
  }
  return lines;
}

module.exports = { rankedExpenses, handleRank };
