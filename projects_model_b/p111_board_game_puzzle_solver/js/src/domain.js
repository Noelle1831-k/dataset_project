"use strict";

const STAGED = "STAGED";
const PLAYED = "PLAYED";
const ANY = "ANY";
const KINDS = Object.freeze(["TILE", "BONUS", "TRAP"]);
const MULTIPLIERS = Object.freeze({ TILE: 1, BONUS: 2, TRAP: -1 });

function createPiece(pieceId, x, y, value, cost, kind) {
  return {
    id: pieceId,
    x,
    y,
    value,
    cost,
    kind,
    status: STAGED,
    playedTick: 0,
  };
}

function potentialPoints(piece) {
  return piece.value * MULTIPLIERS[piece.kind];
}

function statusCode(piece) {
  return piece.status === PLAYED ? 1 : 0;
}

function fieldValue(piece, field) {
  switch (field) {
    case "id":
      return piece.id;
    case "x":
      return piece.x;
    case "y":
      return piece.y;
    case "value":
      return piece.value;
    case "cost":
      return piece.cost;
    case "points":
      return potentialPoints(piece);
    case "status":
      return statusCode(piece);
    default:
      throw new Error("unknown field");
  }
}

function checkInvariants(piece, rows, cols) {
  const validCell = piece.x >= 0 && piece.x < rows &&
    piece.y >= 0 && piece.y < cols;
  const validValue = piece.value >= 1 && piece.value <= 999;
  const validCost = piece.cost >= 1 && piece.cost <= 200;
  if (!validCell || !validValue || !validCost || !KINDS.includes(piece.kind)) {
    throw new Error("piece invariant");
  }
  return piece;
}

function cellKey(piece) {
  return `${piece.x},${piece.y}`;
}

module.exports = {
  STAGED,
  PLAYED,
  ANY,
  KINDS,
  createPiece,
  potentialPoints,
  statusCode,
  fieldValue,
  checkInvariants,
  cellKey,
};
