"use strict";

const { parseRanged } = require("./parser");

const MAX_RANK = 500;

function compareRank(left, right) {
  if (left.kills !== right.kills) {
    return right.kills - left.kills;
  }
  if (left.hp !== right.hp) {
    return right.hp - left.hp;
  }
  if (left.uid < right.uid) {
    return -1;
  }
  if (left.uid > right.uid) {
    return 1;
  }
  return 0;
}

function sortRanked(arena) {
  return arena.order.slice().sort(compareRank);
}

function cmdRank(arena, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const parsed = parseRanged(tokens[1], 1, MAX_RANK);
  if (!parsed.ok) {
    return ["ERR ARG"];
  }
  const ranked = sortRanked(arena);
  let count = ranked.length;
  if (parsed.value < count) {
    count = parsed.value;
  }
  const lines = ["OK RANK " + String(count)];
  let position = 0;
  while (position < count) {
    const unit = ranked[position];
    lines.push(String(position + 1) + " " + unit.uid + " " + String(unit.kills) + " "
      + String(unit.hp) + " " + String(unit.atk));
    position += 1;
  }
  return lines;
}

module.exports = { MAX_RANK, compareRank, sortRanked, cmdRank };
