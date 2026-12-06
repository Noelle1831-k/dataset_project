"use strict";

const analytics = require("./analytics");
const history = require("./history");

function swapSlots(puzzle, first, second) {
  if (first === second) {
    return false;
  }
  history.record(puzzle, "swap", first, second, 0);
  const saved = puzzle.slots[first];
  puzzle.slots[first] = puzzle.slots[second];
  puzzle.slots[second] = saved;
  return true;
}

function rotatePiece(puzzle, slot, degrees) {
  if (degrees !== 90 && degrees !== 180 && degrees !== 270) {
    return false;
  }
  const piece = puzzle.slots[slot];
  history.record(puzzle, "rotate", slot, 0, degrees);
  puzzle.rotations[piece] = (puzzle.rotations[piece] + degrees) % 360;
  return true;
}

function findHint(puzzle) {
  for (let slot = 0; slot < puzzle.n; slot += 1) {
    if (puzzle.slots[slot] === slot) {
      const piece = puzzle.slots[slot];
      const rotation = puzzle.rotations[piece];
      if (rotation !== 0) {
        return { kind: "rotate", first: slot, second: 0, gain: 40 };
      }
    }
  }
  let bestGain = 0;
  let bestFirst = -1;
  let bestSecond = -1;
  for (let first = 0; first < puzzle.n; first += 1) {
    for (let second = first + 1; second < puzzle.n; second += 1) {
      const before = analytics.slotPoints(puzzle, first) +
        analytics.slotPoints(puzzle, second);
      const pieceA = puzzle.slots[first];
      const pieceB = puzzle.slots[second];
      const after = analytics.piecePoints(puzzle, pieceB, first) +
        analytics.piecePoints(puzzle, pieceA, second);
      const gain = after - before;
      if (gain > bestGain) {
        bestGain = gain;
        bestFirst = first;
        bestSecond = second;
      }
    }
  }
  if (bestFirst >= 0) {
    return { kind: "swap", first: bestFirst, second: bestSecond, gain: bestGain };
  }
  return { kind: "none", first: 0, second: 0, gain: 0 };
}

function solvePuzzle(puzzle) {
  let moves = 0;
  for (let slot = 0; slot < puzzle.n; slot += 1) {
    const piece = puzzle.slots[slot];
    const rotation = puzzle.rotations[piece];
    if (rotation !== 0) {
      rotatePiece(puzzle, slot, (360 - rotation) % 360);
      moves += 1;
    }
  }
  for (let target = 0; target < puzzle.n; target += 1) {
    if (puzzle.slots[target] === target) {
      continue;
    }
    let found = target + 1;
    while (found < puzzle.n && puzzle.slots[found] !== target) {
      found += 1;
    }
    if (found < puzzle.n) {
      swapSlots(puzzle, target, found);
      moves += 1;
    }
  }
  return moves;
}

module.exports = { swapSlots, rotatePiece, findHint, solvePuzzle };
