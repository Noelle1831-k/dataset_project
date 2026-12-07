'use strict';

const store = require('./store');

function topPlaced(state) {
  const placed = [];
  for (const piece of state.pieces.values()) {
    if (piece.placed) {
      placed.push(piece);
    }
  }
  placed.sort((left, right) => {
    const leftCount = store.cellCount(left);
    const rightCount = store.cellCount(right);
    if (leftCount !== rightCount) {
      return rightCount - leftCount;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return placed;
}

function compareKey(left, right) {
  for (let i = 0; i < left.length; i += 1) {
    if (typeof left[i] === 'string') {
      if (left[i] < right[i]) {
        return -1;
      }
      if (left[i] > right[i]) {
        return 1;
      }
    } else {
      if (left[i] < right[i]) {
        return -1;
      }
      if (left[i] > right[i]) {
        return 1;
      }
    }
  }
  return 0;
}

function fitsHint(state, cells) {
  for (const cell of cells) {
    const x = cell[0];
    const y = cell[1];
    if (x < 0 || y < 0 || x >= state.width || y >= state.height) {
      return false;
    }
    if (store.boardGet(state, x, y) !== 0) {
      return false;
    }
  }
  return true;
}

function findHint(state) {
  let best = null;
  let bestKey = null;
  let freeCells = 0;
  for (const value of state.board) {
    if (value === 0) {
      freeCells += 1;
    }
  }
  const unplaced = [];
  for (const piece of state.pieces.values()) {
    if (!piece.placed) {
      unplaced.push(piece);
    }
  }
  unplaced.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  for (const piece of unplaced) {
    const count = store.cellCount(piece);
    if (count > freeCells) {
      continue;
    }
    if (best !== null) {
      if (count < -bestKey[0]) {
        continue;
      }
      if (count === -bestKey[0] && piece.id > best.piece.id) {
        continue;
      }
    }
    for (let x = 0; x < state.width; x += 1) {
      for (let y = 0; y < state.height; y += 1) {
        for (let rot = 0; rot < 4; rot += 1) {
          const cells = store.pieceCells(piece, x, y, rot);
          if (!fitsHint(state, cells)) {
            continue;
          }
          const key = [-count, piece.id, x, y, rot];
          if (bestKey === null || compareKey(key, bestKey) < 0) {
            bestKey = key;
            best = { piece, x, y, rot, count };
          }
        }
      }
    }
  }
  return best;
}

module.exports = { topPlaced, compareKey, fitsHint, findHint };
