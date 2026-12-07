"use strict";

const PLACE_OP = "PLACE";

function recordPlace(engine, pieceId, cells) {
  const entry = { op: PLACE_OP, id: pieceId, cells: cells.slice() };
  engine.history.push(entry);
  return entry;
}

function historyDepth(engine) {
  return engine.history.length;
}

function undoSteps(engine, steps) {
  if (steps < 1 || steps > engine.history.length) {
    return null;
  }
  let done = 0;
  while (done < steps) {
    const entry = engine.history.pop();
    const piece = engine.pieces.get(entry.id);
    for (let index = 0; index < entry.cells.length; index += 1) {
      const cell = entry.cells[index];
      engine.occupied[cell[1]][cell[0]] = null;
    }
    piece.placed = false;
    done += 1;
  }
  return engine.history.length;
}

function resetHistory(engine) {
  engine.history = [];
  return 0;
}

module.exports = { recordPlace, historyDepth, undoSteps, resetHistory };
