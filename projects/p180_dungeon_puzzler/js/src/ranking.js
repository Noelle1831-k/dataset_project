"use strict";

const parser = require("./parser");

function metric(puzzle) {
  const denom = puzzle.difficulty + puzzle.hints * 10 + 1;
  return Math.floor((puzzle.reward * 1000) / denom);
}

function compare(left, right) {
  const a = metric(left);
  const b = metric(right);
  if (a !== b) {
    return b - a;
  }
  if (left.difficulty !== right.difficulty) {
    return left.difficulty - right.difficulty;
  }
  return left.pid - right.pid;
}

function ordering(puzzles) {
  const ordered = puzzles.slice();
  ordered.sort(compare);
  return ordered;
}

function doRank(store, tok) {
  if (!store.ready) {
    return ["ERR INIT"];
  }
  if (!parser.arity(tok, 2)) {
    return ["ERR ARG"];
  }
  const limit = parser.toIntRange(tok[1], 1, 20);
  if (!limit.ok) {
    return ["ERR ARG"];
  }
  const ordered = ordering(store.unsolved());
  const lines = [];
  let shown = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    if (shown >= limit.value) {
      break;
    }
    shown += 1;
    const puzzle = ordered[i];
    lines.push("RANK " + String(shown) + " " + String(puzzle.pid) + " " + String(metric(puzzle)));
  }
  lines.push("END " + String(shown));
  return lines;
}

module.exports = { metric, compare, ordering, doRank };
