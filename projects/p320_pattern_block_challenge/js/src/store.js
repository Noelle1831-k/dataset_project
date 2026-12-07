'use strict';

const BASE_SHAPES = {
  SQ: [[0, 0], [1, 0], [0, 1], [1, 1]],
  LN: [[0, 0], [1, 0], [2, 0]],
  L: [[0, 0], [0, 1], [0, 2], [1, 2]],
  T: [[0, 0], [1, 0], [2, 0], [1, 1]],
  Z: [[0, 0], [1, 0], [1, 1], [2, 1]],
};
const MAX_DIM = 40;
const MAX_PIECES = 512;

function createPiece(id, shape, size) {
  return { id, shape, size, x: -1, y: -1, rot: 0, placed: false };
}

function clonePiece(piece) {
  return {
    id: piece.id,
    shape: piece.shape,
    size: piece.size,
    x: piece.x,
    y: piece.y,
    rot: piece.rot,
    placed: piece.placed,
  };
}

function createState() {
  return {
    initialized: false,
    width: 0,
    height: 0,
    board: [],
    pieces: new Map(),
    history: [],
  };
}

function resetState(state, width, height) {
  state.initialized = true;
  state.width = width;
  state.height = height;
  state.board = new Array(width * height).fill(0);
  state.pieces = new Map();
  state.history = [];
}

function rotatedShape(shape, rot) {
  let points = BASE_SHAPES[shape].map((point) => [point[0], point[1]]);
  const turns = rot % 4;
  for (let i = 0; i < turns; i += 1) {
    points = points.map((point) => [point[1], -point[0]]);
  }
  let minX = points[0][0];
  let minY = points[0][1];
  for (const point of points) {
    if (point[0] < minX) {
      minX = point[0];
    }
    if (point[1] < minY) {
      minY = point[1];
    }
  }
  return points.map((point) => [point[0] - minX, point[1] - minY]);
}

function cellCount(piece) {
  return BASE_SHAPES[piece.shape].length * piece.size * piece.size;
}

function pieceCells(piece, originX, originY, rot) {
  const cells = [];
  const base = rotatedShape(piece.shape, rot);
  for (const point of base) {
    for (let dy = 0; dy < piece.size; dy += 1) {
      for (let dx = 0; dx < piece.size; dx += 1) {
        cells.push([originX + point[0] * piece.size + dx,
                    originY + point[1] * piece.size + dy]);
      }
    }
  }
  return cells;
}

function boardGet(state, x, y) {
  return state.board[y * state.width + x];
}

function boardSet(state, x, y, value) {
  state.board[y * state.width + x] = value;
}

function clearPiece(state, piece) {
  if (!piece.placed) {
    return 0;
  }
  const cells = pieceCells(piece, piece.x, piece.y, piece.rot);
  for (const cell of cells) {
    boardSet(state, cell[0], cell[1], 0);
  }
  return cells.length;
}

function markPiece(state, piece) {
  const cells = pieceCells(piece, piece.x, piece.y, piece.rot);
  for (const cell of cells) {
    boardSet(state, cell[0], cell[1], 1);
  }
  return cells.length;
}

function cellsFit(state, cells) {
  for (const cell of cells) {
    const x = cell[0];
    const y = cell[1];
    if (x < 0 || y < 0 || x >= state.width || y >= state.height) {
      return false;
    }
    if (boardGet(state, x, y) !== 0) {
      return false;
    }
  }
  return true;
}

module.exports = {
  BASE_SHAPES,
  MAX_DIM,
  MAX_PIECES,
  createPiece,
  clonePiece,
  createState,
  resetState,
  rotatedShape,
  cellCount,
  pieceCells,
  boardGet,
  boardSet,
  clearPiece,
  markPiece,
  cellsFit,
};
