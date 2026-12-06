"use strict";

const analytics = require("./analytics");

function rankKey(puzzle) {
  return {
    pct: analytics.completionPct(puzzle),
    fixed: analytics.countFixed(puzzle),
    id: puzzle.id,
  };
}

function rankPuzzles(puzzles) {
  const ordered = puzzles.slice();
  ordered.sort((left, right) => {
    const a = rankKey(left);
    const b = rankKey(right);
    if (a.pct !== b.pct) {
      return b.pct - a.pct;
    }
    if (a.fixed !== b.fixed) {
      return b.fixed - a.fixed;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

function topK(puzzles, limit) {
  if (limit <= 0) {
    return [];
  }
  return rankPuzzles(puzzles).slice(0, limit);
}

function rankPosition(puzzles, puzzleId) {
  const ordered = rankPuzzles(puzzles);
  for (let index = 0; index < ordered.length; index += 1) {
    if (ordered[index].id === puzzleId) {
      return index + 1;
    }
  }
  return 0;
}

module.exports = { rankKey, rankPuzzles, topK, rankPosition };
