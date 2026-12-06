"use strict";

function piecePoints(puzzle, piece, slot) {
  if (piece !== slot) {
    return 0;
  }
  if (puzzle.rotations[piece] === 0) {
    return 100;
  }
  return 60;
}

function slotPoints(puzzle, slot) {
  return piecePoints(puzzle, puzzle.slots[slot], slot);
}

function puzzlePoints(puzzle) {
  let total = 0;
  for (let slot = 0; slot < puzzle.n; slot += 1) {
    total += slotPoints(puzzle, slot);
  }
  return total;
}

function completionPct(puzzle) {
  const maximum = puzzle.n * 100;
  if (maximum === 0) {
    return 0;
  }
  return Math.floor((puzzlePoints(puzzle) * 100) / maximum);
}

function countFixed(puzzle) {
  let fixed = 0;
  for (let slot = 0; slot < puzzle.n; slot += 1) {
    const piece = puzzle.slots[slot];
    if (piece === slot && puzzle.rotations[piece] === 0) {
      fixed += 1;
    }
  }
  return fixed;
}

function meanPct(puzzles) {
  if (puzzles.length === 0) {
    return 0;
  }
  let total = 0;
  for (const puzzle of puzzles) {
    total += completionPct(puzzle);
  }
  return Math.floor(total / puzzles.length);
}

function medianPct(puzzles) {
  if (puzzles.length === 0) {
    return 0;
  }
  const values = puzzles.map((puzzle) => completionPct(puzzle)).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function statsLine(store) {
  const puzzles = store.all();
  const pieces = puzzles.reduce((sum, puzzle) => sum + puzzle.n, 0);
  const solved = puzzles.filter((puzzle) => completionPct(puzzle) === 100).length;
  return [
    "STATS",
    puzzles.length,
    store.categories().length,
    pieces,
    solved,
    meanPct(puzzles),
    medianPct(puzzles),
  ].join(" ");
}

module.exports = {
  piecePoints,
  slotPoints,
  puzzlePoints,
  completionPct,
  countFixed,
  meanPct,
  medianPct,
  statsLine,
};
