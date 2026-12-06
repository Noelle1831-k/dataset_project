"use strict";

const { parseInteger, compareIds } = require("./parser");

const MAX_TOP = 50;

function compareRank(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return compareIds(left.id, right.id);
}

function topLevels(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const k = parseInteger(toks[1]);
  if (k === null) {
    return ["ERR SYNTAX"];
  }
  if (k < 1 || k > MAX_TOP) {
    return ["ERR BAD_K"];
  }
  const solved = store.solved();
  if (solved.length === 0) {
    return ["TOP 0"];
  }
  const ordered = solved.slice();
  ordered.sort(compareRank);
  const picked = ordered.slice(0, k);
  const lines = ["TOP " + picked.length];
  let position = 1;
  for (const level of picked) {
    lines.push("RANK " + position + " " + level.id + " " + level.score + " " + level.attempts);
    position += 1;
  }
  return lines;
}

function bestScore(store) {
  let best = 0;
  for (const level of store.solved()) {
    if (level.score > best) {
      best = level.score;
    }
  }
  return best;
}

module.exports = { MAX_TOP, compareRank, topLevels, bestScore };
