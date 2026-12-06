"use strict";

function normalize(angle) {
  return ((angle % 360) + 360) % 360;
}

function record(puzzle, kind, first, second, degrees) {
  puzzle.history.push({ kind, first, second, degrees });
}

function undoOne(puzzle) {
  if (puzzle.history.length === 0) {
    return false;
  }
  const action = puzzle.history.pop();
  if (action.kind === "swap") {
    const saved = puzzle.slots[action.first];
    puzzle.slots[action.first] = puzzle.slots[action.second];
    puzzle.slots[action.second] = saved;
    return true;
  }
  if (action.kind === "rotate") {
    const piece = puzzle.slots[action.first];
    puzzle.rotations[piece] = normalize(
      puzzle.rotations[piece] - action.degrees
    );
    return true;
  }
  return false;
}

function undo(puzzle, steps) {
  if (steps < 0 || steps > puzzle.history.length) {
    return null;
  }
  for (let count = 0; count < steps; count += 1) {
    undoOne(puzzle);
  }
  return steps;
}

module.exports = { normalize, record, undoOne, undo };
