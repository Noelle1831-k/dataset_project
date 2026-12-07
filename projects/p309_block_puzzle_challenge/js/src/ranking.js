"use strict";

const { parseIntStrict } = require("./parser");

function sortKey(entry) {
  return [-entry.score, -entry.steps, entry.game];
}

function rankedEntries(state) {
  const ordered = state.leaderboard.slice();
  ordered.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.steps !== right.steps) {
      return right.steps - left.steps;
    }
    return left.game - right.game;
  });
  return ordered;
}

function cmdScores(state, args) {
  if (args.length > 1) {
    return ["ERR ARGS"];
  }
  let limit = 5;
  if (args.length === 1) {
    const value = parseIntStrict(args[0]);
    if (value === null) {
      return ["ERR ARGS"];
    }
    if (value < 1 || value > 20) {
      return ["ERR RANGE"];
    }
    limit = value;
  }
  const ordered = rankedEntries(state);
  const lines = [];
  let pos = 0;
  while (pos < ordered.length && pos < limit) {
    const entry = ordered[pos];
    lines.push(
      "RANK " + (pos + 1) + " " + entry.game + " " + entry.score + " " + entry.steps
    );
    pos += 1;
  }
  lines.push("TOTAL " + ordered.length);
  return lines;
}

module.exports = { sortKey, rankedEntries, cmdScores };
