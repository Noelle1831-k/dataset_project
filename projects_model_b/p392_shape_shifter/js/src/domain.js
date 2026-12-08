"use strict";

const SHAPES = ["SQUARE", "TRIANGLE", "CIRCLE"];
const MAX_ROWS = 6;
const MAX_COLS = 6;
const EXACT_POINTS = 100;
const PARTIAL_POINTS = 45;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createPiece(ident, shape, x, y, rot) {
  return {
    id: ident,
    shape,
    x,
    y,
    rot,
    clone() {
      return createPiece(this.id, this.shape, this.x, this.y, this.rot);
    },
  };
}

function createPuzzle(rows, cols, cells) {
  if (rows < 1 || cols < 1 || rows > MAX_ROWS || cols > MAX_COLS) throw new DomainError("ARG");
  if (cells.length !== rows * cols) throw new DomainError("ARG");
  const slotShape = Array(rows * cols).fill(null);
  const slotRot = Array(rows * cols).fill(0);
  let slots = 0;
  for (let idx = 0; idx < cells.length; idx += 1) {
    const cell = cells[idx];
    if (cell.shape === null) continue;
    if (!SHAPES.includes(cell.shape) || cell.rot < 0 || cell.rot > 3) throw new DomainError("PATTERN");
    slotShape[idx] = cell.shape;
    slotRot[idx] = cell.rot;
    slots += 1;
  }
  return {
    rows, cols, slotShape, slotRot, slots,
    targetAt(x, y) {
      if (x < 0 || y < 0 || x >= this.cols || y >= this.rows) return null;
      const idx = y * this.cols + x;
      if (this.slotShape[idx] === null) return null;
      return { shape: this.slotShape[idx], rot: this.slotRot[idx] };
    },
    clone() {
      return {
        rows: this.rows, cols: this.cols, slots: this.slots,
        slotShape: this.slotShape.slice(), slotRot: this.slotRot.slice(),
        targetAt: this.targetAt, clone: this.clone,
      };
    },
  };
}

function capacity(puzzle) {
  return puzzle.rows * puzzle.cols + 8;
}

function validId(ident) {
  if (ident.length < 1 || ident.length > 12) return false;
  for (const ch of ident) {
    if (!(/[A-Za-z0-9_]/).test(ch)) return false;
  }
  return true;
}

function buildPiece(ident, shape, x, y, rot, puzzle) {
  if (!validId(ident)) throw new DomainError("ID");
  if (!SHAPES.includes(shape)) throw new DomainError("SHAPE");
  if (x < 0 || x >= puzzle.cols || y < 0 || y >= puzzle.rows) throw new DomainError("BOUNDS");
  if (rot < 0 || rot > 3) throw new DomainError("ARG");
  return createPiece(ident, shape, x, y, rot);
}

function classify(piece, puzzle) {
  const target = puzzle.targetAt(piece.x, piece.y);
  if (target === null) return { points: 0, label: "OFF" };
  if (target.shape !== piece.shape) return { points: 0, label: "MISMATCH" };
  if (target.rot === piece.rot) return { points: EXACT_POINTS, label: "EXACT" };
  return { points: PARTIAL_POINTS, label: "PARTIAL" };
}

function boardState(pieceCount, exact, slots) {
  if (pieceCount === 0) return "EMPTY";
  if (exact === slots && pieceCount === slots) return "SOLVED";
  return "ACTIVE";
}

module.exports = { SHAPES, DomainError, createPiece, createPuzzle, capacity, validId, buildPiece, classify, boardState };
