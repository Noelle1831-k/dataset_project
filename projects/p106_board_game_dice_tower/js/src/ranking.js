"use strict";

const parser = require("./parser");

function compareRolls(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  return left.id - right.id;
}

function ranked(state, limit) {
  const ordered = state.rolls.slice().sort(compareRolls);
  if (limit < ordered.length) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function cmdRank(state, tokens) {
  const values = parser.parseArgs(tokens, 1);
  if (values === null) {
    return ["ERR BAD_ARGS"];
  }
  const limit = values[0];
  if (limit < 0) {
    return ["ERR BAD_RANGE"];
  }
  const lines = [];
  const ordered = ranked(state, limit);
  let position = 1;
  for (const roll of ordered) {
    lines.push("RANK " + position + " " + roll.id + " " + roll.total);
    position += 1;
  }
  lines.push("END " + ordered.length);
  return lines;
}

module.exports = { compareRolls, ranked, cmdRank };
