"use strict";

const BASE_SHAPES = {
  S: [[0, 0], [1, 0], [0, 1], [1, 1]],
  T: [[0, 0], [1, 0], [2, 0], [0, 1], [0, 2]],
  C: [[1, 0], [0, 1], [1, 1], [2, 1], [1, 2]],
};

const MASKS = ["FULL", "RING", "DIAG", "CORNER", "HALF"];

function orientCells(kind, rot, flip) {
  const out = [];
  const base = BASE_SHAPES[kind];
  for (let index = 0; index < base.length; index += 1) {
    let x = flip === 1 ? -base[index][0] : base[index][0];
    let y = base[index][1];
    let step = 0;
    while (step < rot) {
      const nextX = y;
      const nextY = -x;
      x = nextX;
      y = nextY;
      step += 1;
    }
    out.push([x, y]);
  }
  let minX = out[0][0];
  let minY = out[0][1];
  for (let index = 1; index < out.length; index += 1) {
    if (out[index][0] < minX) {
      minX = out[index][0];
    }
    if (out[index][1] < minY) {
      minY = out[index][1];
    }
  }
  const shifted = [];
  for (let index = 0; index < out.length; index += 1) {
    shifted.push([out[index][0] - minX, out[index][1] - minY]);
  }
  shifted.sort((left, right) => {
    if (left[1] !== right[1]) {
      return left[1] - right[1];
    }
    return left[0] - right[0];
  });
  return shifted;
}

function buildMask(width, height, mask) {
  const grid = [];
  for (let y = 0; y < height; y += 1) {
    const row = [];
    for (let x = 0; x < width; x += 1) {
      let keep = false;
      if (mask === "FULL") {
        keep = true;
      } else if (mask === "RING") {
        keep = x === 0 || y === 0 || x === width - 1 || y === height - 1;
      } else if (mask === "DIAG") {
        keep = x === y;
      } else if (mask === "CORNER") {
        keep = (x === 0 || x === width - 1) && (y === 0 || y === height - 1);
      } else if (mask === "HALF") {
        keep = x >= Math.floor(width / 2);
      }
      row.push(keep);
    }
    grid.push(row);
  }
  return grid;
}

function createEngine(width, height, mask) {
  const occupied = [];
  for (let y = 0; y < height; y += 1) {
    const row = [];
    for (let x = 0; x < width; x += 1) {
      row.push(null);
    }
    occupied.push(row);
  }
  return {
    w: width,
    h: height,
    mask,
    target: buildMask(width, height, mask),
    occupied,
    pieces: new Map(),
    order: [],
    history: [],
  };
}

function inBounds(engine, x, y) {
  return x >= 0 && y >= 0 && x < engine.w && y < engine.h;
}

function isTarget(engine, x, y) {
  if (!inBounds(engine, x, y)) {
    return false;
  }
  return engine.target[y][x];
}

function isFree(engine, x, y) {
  if (!inBounds(engine, x, y)) {
    return false;
  }
  return engine.occupied[y][x] === null;
}

function targetCount(engine) {
  let total = 0;
  for (let y = 0; y < engine.h; y += 1) {
    for (let x = 0; x < engine.w; x += 1) {
      if (engine.target[y][x]) {
        total += 1;
      }
    }
  }
  return total;
}

function coveredCount(engine) {
  let total = 0;
  for (let y = 0; y < engine.h; y += 1) {
    for (let x = 0; x < engine.w; x += 1) {
      if (engine.occupied[y][x] !== null) {
        total += 1;
      }
    }
  }
  return total;
}

function findPiece(engine, pieceId) {
  if (engine.pieces.has(pieceId)) {
    return engine.pieces.get(pieceId);
  }
  return null;
}

module.exports = {
  BASE_SHAPES,
  MASKS,
  orientCells,
  buildMask,
  createEngine,
  inBounds,
  isTarget,
  isFree,
  targetCount,
  coveredCount,
  findPiece,
};
