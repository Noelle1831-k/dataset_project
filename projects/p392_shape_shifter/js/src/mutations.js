"use strict";

const { Piece, shapeCells, targetHitCount, validatePlacement } = require("./store");
const { recordSnapshot } = require("./history");

const MAX_PIECES = 50;

function addPiece(game, id, kind, size) {
  if (Object.prototype.hasOwnProperty.call(game.pieces, id)) {
    return "ERR DUPLICATE";
  }
  if (Object.keys(game.pieces).length >= MAX_PIECES) {
    return "ERR LIMIT";
  }
  recordSnapshot(game, "ADD");
  game.pieces[id] = new Piece(id, kind, size);
  return "OK ADD " + id;
}

function placePiece(game, id, x, y) {
  const piece = game.pieces[id];
  if (piece === undefined) {
    return "ERR MISSING";
  }
  const check = validatePlacement(game, piece, x, y, piece.rot);
  if (check !== "OK") {
    return check;
  }
  const prospective = [];
  for (const [dx, dy] of shapeCells(piece.kind, piece.size, piece.rot)) {
    prospective.push([x + dx, y + dy]);
  }
  const covered = targetHitCount(game, prospective);
  recordSnapshot(game, "PLACE");
  piece.placed = true;
  piece.x = x;
  piece.y = y;
  return "OK PLACE " + id + " covered=" + covered;
}

function rotatePiece(game, id) {
  const piece = game.pieces[id];
  if (piece === undefined) {
    return "ERR MISSING";
  }
  const newRot = (piece.rot + 1) % 4;
  if (piece.placed) {
    const check = validatePlacement(game, piece, piece.x, piece.y, newRot);
    if (check !== "OK") {
      return check;
    }
  }
  recordSnapshot(game, "ROTATE");
  piece.rot = newRot;
  return "OK ROTATE " + id + " rot=" + newRot;
}

function removePiece(game, id) {
  if (!Object.prototype.hasOwnProperty.call(game.pieces, id)) {
    return "ERR MISSING";
  }
  recordSnapshot(game, "REMOVE");
  delete game.pieces[id];
  return "OK REMOVE " + id;
}

function placedCount(game) {
  let total = 0;
  for (const piece of Object.values(game.pieces)) {
    if (piece.placed) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  addPiece,
  placePiece,
  rotatePiece,
  removePiece,
  placedCount,
};
