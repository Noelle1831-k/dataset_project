"use strict";

const analytics = require("./analytics");
const ranking = require("./ranking");

function selectCategory(store, category) {
  const chosen = [];
  for (const puzzle of store.all()) {
    if (category === "*" || puzzle.category === category) {
      chosen.push(puzzle);
    }
  }
  return chosen;
}

function listLines(store, category, limit) {
  const chosen = selectCategory(store, category);
  const ordered = ranking.rankPuzzles(chosen);
  let shown = ordered.length;
  if (limit !== null && limit < shown) {
    shown = limit;
  }
  const lines = [`LIST ${category} ${shown}`];
  for (let index = 0; index < shown; index += 1) {
    const puzzle = ordered[index];
    const fixed = analytics.countFixed(puzzle);
    const pct = analytics.completionPct(puzzle);
    lines.push(
      `ITEM ${index + 1} ${puzzle.id} ${pct} ${fixed} ${puzzle.n}`
    );
  }
  return lines;
}

function findPuzzlesByPrefix(store, prefix) {
  const result = [];
  for (const puzzle of store.all()) {
    if (puzzle.id.startsWith(prefix)) {
      result.push(puzzle);
    }
  }
  return result;
}

module.exports = { selectCategory, listLines, findPuzzlesByPrefix };
