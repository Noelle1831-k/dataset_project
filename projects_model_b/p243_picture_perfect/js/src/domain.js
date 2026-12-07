"use strict";
// Puzzle entities, quarter-turn geometry and deterministic fit scoring.

const IDLE = "idle";
const PLACED = "placed";
const BOARD_LIMIT = 49;
const FIT_MIN = 0;
const FIT_MAX = 100;
const EDGE_MATCH = 25;
const EDGE_CLASH = -15;
const GRADE_CUTS = [25, 50, 75];

function createPiece(id, row, col, edges) {
  return {
    id,
    row,
    col,
    edges: edges.slice(),
    rot: 0,
    placed: false,
    fit: 0,
    state() {
      return this.placed ? PLACED : IDLE;
    },
    slot() {
      return [this.row, this.col];
    },
  };
}

function buildPiece(id, row, col, edges) {
  if (edges.length !== 4) {
    throw new Error("edge quartet required");
  }
  if (id < 1 || id > 9999 || row < 0 || row > BOARD_LIMIT || col < 0 || col > BOARD_LIMIT) {
    throw new Error("piece bounds violated");
  }
  for (const code of edges) {
    if (code < 0 || code > 9) {
      throw new Error("edge code out of range");
    }
  }
  return createPiece(id, row, col, edges);
}

function edgeOn(piece, side) {
  return piece.edges[((side - piece.rot) % 4 + 4) % 4];
}

function opposite(side) {
  return (side + 2) % 4;
}

function neighbourSlot(row, col, side) {
  let nextRow = row;
  let nextCol = col;
  if (side === 0) {
    nextRow -= 1;
  } else if (side === 1) {
    nextCol += 1;
  } else if (side === 2) {
    nextRow += 1;
  } else {
    nextCol -= 1;
  }
  if (nextRow < 0 || nextCol < 0 || nextRow > BOARD_LIMIT || nextCol > BOARD_LIMIT) {
    return null;
  }
  return [nextRow, nextCol];
}

function evaluateFit(piece, lookup) {
  let total = 0;
  for (let side = 0; side < 4; side += 1) {
    const slot = neighbourSlot(piece.row, piece.col, side);
    if (slot === null) {
      continue;
    }
    const other = lookup(slot[0], slot[1]);
    if (other === null || other === undefined || !other.placed) {
      continue;
    }
    total += edgeOn(piece, side) === edgeOn(other, opposite(side)) ? EDGE_MATCH : EDGE_CLASH;
  }
  return Math.max(FIT_MIN, Math.min(FIT_MAX, total));
}

function gradeOf(fit) {
  let band = 0;
  for (const cut of GRADE_CUTS) {
    if (fit >= cut) {
      band += 1;
    }
  }
  return band;
}

function snapshot(piece) {
  return [piece.id, piece.rot, piece.placed, piece.fit];
}

function restore(piece, before) {
  piece.rot = before[1];
  piece.placed = before[2];
  piece.fit = before[3];
}

module.exports = {
  IDLE, PLACED, BOARD_LIMIT, FIT_MIN, FIT_MAX, EDGE_MATCH, EDGE_CLASH,
  createPiece, buildPiece, edgeOn, opposite, neighbourSlot, evaluateFit, gradeOf, snapshot, restore,
};
