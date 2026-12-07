"use strict";

const { EMPTY_ID, Board } = require("./store");

function recomputeLock(piece) {
  piece.locked = piece.isCorrect() ? 1 : 0;
}

function doPlace(board, journal, pid, row, col, rot) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return { ok: false, code: "UNKNOWN_ID" };
  }
  const idx = board.indexOf(row, col);
  if (idx < 0) {
    return { ok: false, code: "RANGE" };
  }
  const owner = board.slots[idx];
  if (owner !== EMPTY_ID && owner !== pid) {
    return { ok: false, code: "OCCUPIED" };
  }
  const oldState = { slot: piece.placed, rot: piece.rot };
  board.attach(pid, row, col);
  piece.rot = rot;
  if (piece.locked === 0 && piece.isCorrect()) {
    piece.locked = 1;
  }
  journal.recordPlace(pid, oldState);
  return { ok: true, payload: [pid, row, col, rot] };
}

function doRotate(board, journal, pid, delta) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return { ok: false, code: "UNKNOWN_ID" };
  }
  const oldRot = piece.rot;
  const next = (((oldRot + delta) % 360) + 360) % 360;
  piece.rot = next;
  if (piece.locked === 0 && piece.isCorrect()) {
    piece.locked = 1;
  }
  journal.recordRotate(pid, oldRot);
  return { ok: true, payload: [pid, next] };
}

function doHint(board, journal, pid) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return { ok: false, code: "UNKNOWN_ID" };
  }
  const flag = piece.isCorrect() ? 1 : 0;
  journal.recordHint(pid);
  return { ok: true, payload: [pid, flag] };
}

function doInit(journal, rows, cols) {
  journal.clear();
  return new Board(rows, cols);
}

function reversePlace(board, pid, oldState) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return;
  }
  if (piece.placed >= 0) {
    board.slots[piece.placed] = EMPTY_ID;
  }
  piece.placed = oldState.slot;
  piece.rot = oldState.rot;
  if (oldState.slot >= 0) {
    board.slots[oldState.slot] = pid;
  }
  recomputeLock(piece);
}

function reverseRotate(board, pid, oldRot) {
  const piece = board.getPiece(pid);
  if (piece === null) {
    return;
  }
  piece.rot = oldRot;
  recomputeLock(piece);
}

module.exports = {
  doPlace,
  doRotate,
  doHint,
  doInit,
  reversePlace,
  reverseRotate,
  recomputeLock,
};
