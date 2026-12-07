"use strict";

// Deterministic multi-key ranking used by the RANK command.

const { parseBounded } = require("./parser");

function rankRows(items) {
  const rows = items.slice();
  rows.sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    return left.id - right.id;
  });
  return rows;
}

function cmdRank(tokens, store) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const limitCheck = parseBounded(tokens[0], 1, 1000000);
  if (limitCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (limitCheck.status === "range") {
    return "ERR RANGE";
  }
  const rows = rankRows(store.sortedItems());
  let returned = rows.length;
  if (limitCheck.value < returned) {
    returned = limitCheck.value;
  }
  const lines = ["RANK " + returned];
  let pos = 1;
  let index = 0;
  while (index < returned) {
    const item = rows[index];
    lines.push("R " + pos + " " + item.id + " " + item.score);
    pos += 1;
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { rankRows, cmdRank };
