"use strict";

const SLOT_FIT = 120;
const ROT_FIT = 80;
const HINT_COST = 10;
const STATES = Object.freeze(["pending", "placed", "solved", "aligned", "twisted", "misplaced"]);

function makePiece(id, cat, targetSlot, targetRot) {
  return {
    id,
    cat,
    targetSlot,
    targetRot,
    slot: 0,
    rot: 0,
    hints: 0,
    moves: 0,
    turns: 0,
  };
}

function pieceFit(piece) {
  const slotPart = piece.slot === piece.targetSlot ? SLOT_FIT : 0;
  const rotPart = piece.rot === piece.targetRot ? ROT_FIT : 0;
  return slotPart + rotPart;
}

function pieceState(piece) {
  if (piece.slot === 0) return "pending";
  if (piece.slot === piece.targetSlot && piece.rot === piece.targetRot) return "solved";
  if (piece.slot === piece.targetSlot) return "aligned";
  if (piece.rot === piece.targetRot) return "twisted";
  return "misplaced";
}

function pieceScore(piece) {
  return Math.max(0, pieceFit(piece) - HINT_COST * piece.hints);
}

module.exports = { SLOT_FIT, ROT_FIT, HINT_COST, STATES, makePiece, pieceFit, pieceState, pieceScore };
