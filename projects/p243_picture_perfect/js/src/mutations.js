"use strict";

const { isIdent, parseIntStrict } = require("./parser");
const { Piece } = require("./store");
const { record } = require("./history");

function err(code) {
  return "ERR " + code;
}

function cmdInit(store, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  const rows = parseIntStrict(tokens[1]);
  const cols = parseIntStrict(tokens[2]);
  if (rows === null || cols === null) {
    return [err("ARGS")];
  }
  if (rows < 1 || rows > 12 || cols < 1 || cols > 12) {
    return [err("RANGE")];
  }
  store.reset();
  store.rows = rows;
  store.cols = cols;
  store.initialized = true;
  store.initCount = 1;
  return ["OK INIT " + rows + " " + cols];
}

function cmdAdd(store, tokens) {
  if (tokens.length !== 6) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const pid = tokens[1];
  if (!isIdent(pid)) {
    return [err("ARGS")];
  }
  const trow = parseIntStrict(tokens[2]);
  const tcol = parseIntStrict(tokens[3]);
  const rot = parseIntStrict(tokens[4]);
  const tone = parseIntStrict(tokens[5]);
  if (trow === null || tcol === null || rot === null || tone === null) {
    return [err("ARGS")];
  }
  if (trow < 0 || trow >= store.rows || tcol < 0 || tcol >= store.cols) {
    return [err("RANGE")];
  }
  if (rot < 0 || rot > 3 || tone < 0 || tone > 99) {
    return [err("RANGE")];
  }
  if (store.pieces.has(pid)) {
    return [err("DUP_ID")];
  }
  if (store.pieces.size >= store.capacity()) {
    return [err("FULL")];
  }
  store.attach(new Piece(pid, trow, tcol, rot, tone));
  record(store, { kind: "add", pid: pid });
  return ["OK ADD " + pid];
}

function cmdPlace(store, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const pid = tokens[1];
  const row = parseIntStrict(tokens[2]);
  const col = parseIntStrict(tokens[3]);
  if (row === null || col === null) {
    return [err("ARGS")];
  }
  if (row < 0 || row >= store.rows || col < 0 || col >= store.cols) {
    return [err("RANGE")];
  }
  const piece = store.pieces.get(pid);
  if (piece === undefined) {
    return [err("NO_PIECE")];
  }
  if (piece.pr === row && piece.pc === col) {
    return ["OK PLACE " + pid + " " + row + " " + col];
  }
  const other = store.occupant(row, col);
  if (other !== null && other !== pid) {
    return [err("SLOT_TAKEN")];
  }
  record(store, { kind: "place", pid: pid, pr: piece.pr, pc: piece.pc,
    rot: piece.rot, base: piece.base });
  store.unplace(piece);
  store.placeAt(piece, row, col);
  return ["OK PLACE " + pid + " " + row + " " + col];
}

function cmdTurn(store, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const pid = tokens[1];
  const q = parseIntStrict(tokens[2]);
  if (q === null) {
    return [err("ARGS")];
  }
  if (q < -3 || q > 3) {
    return [err("RANGE")];
  }
  const piece = store.pieces.get(pid);
  if (piece === undefined) {
    return [err("NO_PIECE")];
  }
  if (q === 0) {
    return ["OK TURN " + pid + " " + piece.rot];
  }
  record(store, { kind: "turn", pid: pid, rot: piece.rot,
    pr: piece.pr, pc: piece.pc });
  piece.rot = (((piece.rot + q) % 4) + 4) % 4;
  return ["OK TURN " + pid + " " + piece.rot];
}

function cmdRemove(store, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const pid = tokens[1];
  const piece = store.pieces.get(pid);
  if (piece === undefined) {
    return [err("NO_PIECE")];
  }
  const snap = piece.snapshot();
  store.detach(pid);
  record(store, { kind: "remove", pid: pid, snap: snap });
  return ["OK REMOVE " + pid];
}

module.exports = { cmdInit, cmdAdd, cmdPlace, cmdTurn, cmdRemove };
