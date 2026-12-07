"use strict";

class Piece {
  constructor(id, kind, size, rot = 0, placed = false, x = 0, y = 0) {
    this.id = id;
    this.kind = kind;
    this.size = size;
    this.rot = rot;
    this.placed = placed;
    this.x = x;
    this.y = y;
  }

  clone() {
    return new Piece(this.id, this.kind, this.size,
      this.rot, this.placed, this.x, this.y);
  }
}

class Game {
  constructor() {
    this.initialized = false;
    this.width = 0;
    this.height = 0;
    this.target = [];
    this.pieces = {};
    this.undoStack = [];
  }

  reset(width, height, mask) {
    this.initialized = true;
    this.width = width;
    this.height = height;
    this.target = [];
    for (let y = 0; y < height; y += 1) {
      const row = [];
      for (let x = 0; x < width; x += 1) {
        row.push(mask[y * width + x] === "1");
      }
      this.target.push(row);
    }
    this.pieces = {};
    this.undoStack = [];
  }
}

function shapeCells(kind, size, rot) {
  const cells = [];
  const turn = rot % 4;
  if (kind === "S") {
    for (let dy = 0; dy < size; dy += 1) {
      for (let dx = 0; dx < size; dx += 1) {
        cells.push([dx, dy]);
      }
    }
  } else if (kind === "T") {
    for (let dy = 0; dy < size; dy += 1) {
      for (let dx = 0; dx <= dy; dx += 1) {
        let point;
        if (turn === 0) {
          point = [dx, dy];
        } else if (turn === 1) {
          point = [dy, size - 1 - dx];
        } else if (turn === 2) {
          point = [size - 1 - dx, size - 1 - dy];
        } else {
          point = [size - 1 - dy, dx];
        }
        cells.push(point);
      }
    }
  } else {
    const center = Math.floor((size - 1) / 2);
    const radius = center;
    for (let dy = 0; dy < size; dy += 1) {
      for (let dx = 0; dx < size; dx += 1) {
        if (Math.abs(dx - center) + Math.abs(dy - center) <= radius) {
          cells.push([dx, dy]);
        }
      }
    }
  }
  return cells;
}

function pieceCells(piece) {
  const local = shapeCells(piece.kind, piece.size, piece.rot);
  return local.map(([dx, dy]) => [piece.x + dx, piece.y + dy]);
}

function inBoard(game, x, y) {
  return x >= 0 && y >= 0 && x < game.width && y < game.height;
}

function occupiedMap(game, ignoreId) {
  const marks = new Map();
  for (const piece of sortedPieces(game)) {
    if (!piece.placed || piece.id === ignoreId) {
      continue;
    }
    for (const [x, y] of pieceCells(piece)) {
      marks.set(y * game.width + x, piece.id);
    }
  }
  return marks;
}

function sortedPieces(game) {
  const ids = Object.keys(game.pieces).map(Number).sort((a, b) => a - b);
  return ids.map((id) => game.pieces[id]);
}

function validatePlacement(game, piece, x, y, rot) {
  if (x < 0 || y < 0 || x + piece.size > game.width || y + piece.size > game.height) {
    return "ERR BOUNDS";
  }
  const marks = occupiedMap(game, piece.id);
  for (const [dx, dy] of shapeCells(piece.kind, piece.size, rot)) {
    const cx = x + dx;
    const cy = y + dy;
    if (!inBoard(game, cx, cy)) {
      return "ERR BOUNDS";
    }
    if (marks.has(cy * game.width + cx)) {
      return "ERR COLLISION";
    }
  }
  return "OK";
}

function targetHitCount(game, cells) {
  let total = 0;
  for (const [x, y] of cells) {
    if (inBoard(game, x, y) && game.target[y][x]) {
      total += 1;
    }
  }
  return total;
}

function clonePieceMap(pieces) {
  const copied = {};
  for (const id of Object.keys(pieces).map(Number).sort((a, b) => a - b)) {
    copied[id] = pieces[id].clone();
  }
  return copied;
}

module.exports = {
  Piece,
  Game,
  shapeCells,
  pieceCells,
  inBoard,
  occupiedMap,
  sortedPieces,
  validatePlacement,
  targetHitCount,
  clonePieceMap,
};
