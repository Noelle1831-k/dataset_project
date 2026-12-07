"use strict";

const history = require("./history");
const store = require("./store");

function registerPiece(engine, pieceId, kind, rot, flip, cells) {
  if (store.findPiece(engine, pieceId) !== null) {
    return "PIECE";
  }
  const piece = {
    id: pieceId,
    kind,
    rot,
    flip,
    cells,
    placed: false,
  };
  engine.pieces.set(pieceId, piece);
  engine.order.push(pieceId);
  return null;
}

function placementError(engine, cells, anchorX, anchorY) {
  for (let index = 0; index < cells.length; index += 1) {
    const cx = anchorX + cells[index][0];
    const cy = anchorY + cells[index][1];
    if (!store.inBounds(engine, cx, cy)) {
      return "BOUNDS";
    }
    if (!store.isTarget(engine, cx, cy)) {
      return "MISFIT";
    }
  }
  for (let index = 0; index < cells.length; index += 1) {
    const cx = anchorX + cells[index][0];
    const cy = anchorY + cells[index][1];
    if (!store.isFree(engine, cx, cy)) {
      return "OCCUPIED";
    }
  }
  return null;
}

function placePiece(engine, pieceId, anchorX, anchorY) {
  const piece = store.findPiece(engine, pieceId);
  if (piece === null) {
    return { error: "PLACE", covered: null };
  }
  if (piece.placed) {
    return { error: "PLACED", covered: null };
  }
  const error = placementError(engine, piece.cells, anchorX, anchorY);
  if (error !== null) {
    return { error, covered: null };
  }
  const covered = [];
  for (let index = 0; index < piece.cells.length; index += 1) {
    const cx = anchorX + piece.cells[index][0];
    const cy = anchorY + piece.cells[index][1];
    engine.occupied[cy][cx] = pieceId;
    covered.push([cx, cy]);
  }
  piece.placed = true;
  history.recordPlace(engine, pieceId, covered);
  return { error: null, covered };
}

module.exports = { registerPiece, placementError, placePiece };
