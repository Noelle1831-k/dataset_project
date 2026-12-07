'use strict';

const store = require('./store');
const ranking = require('./ranking');

function queryBoard(state) {
  const lines = ['BOARD ' + state.width + ' ' + state.height];
  for (let y = 0; y < state.height; y += 1) {
    let row = '';
    for (let x = 0; x < state.width; x += 1) {
      row += store.boardGet(state, x, y) ? '#' : '.';
    }
    lines.push(row);
  }
  return lines;
}

function queryPiece(state, id) {
  const piece = state.pieces.get(id);
  if (piece === undefined) {
    return ['ERR NOT_FOUND'];
  }
  let head = 'PIECE ' + piece.id + ' ' + piece.shape + ' ' + piece.size;
  if (!piece.placed) {
    return [head + ' UNPLACED'];
  }
  head += ' ' + piece.x + ' ' + piece.y + ' ' + piece.rot;
  return [head + ' ' + store.cellCount(piece)];
}

function queryFree(state) {
  const width = state.width;
  const height = state.height;
  const seen = new Array(width * height).fill(false);
  let free = 0;
  let components = 0;
  let largest = 0;
  for (let sy = 0; sy < height; sy += 1) {
    for (let sx = 0; sx < width; sx += 1) {
      if (store.boardGet(state, sx, sy)) {
        continue;
      }
      free += 1;
      const index = sy * width + sx;
      if (seen[index]) {
        continue;
      }
      components += 1;
      let size = 0;
      const queue = [[sx, sy]];
      seen[index] = true;
      while (queue.length > 0) {
        const cell = queue.pop();
        const x = cell[0];
        const y = cell[1];
        size += 1;
        const neighbours = [[x + 1, y], [x - 1, y], [x, y + 1], [x, y - 1]];
        for (const next of neighbours) {
          const nx = next[0];
          const ny = next[1];
          if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
            continue;
          }
          const nindex = ny * width + nx;
          if (seen[nindex] || store.boardGet(state, nx, ny)) {
            continue;
          }
          seen[nindex] = true;
          queue.push([nx, ny]);
        }
      }
      if (size > largest) {
        largest = size;
      }
    }
  }
  return ['FREE ' + free + ' ' + components + ' ' + largest];
}

function queryTop(state, limit) {
  const placed = ranking.topPlaced(state);
  const shown = placed.slice(0, limit);
  const lines = ['TOP ' + shown.length];
  for (const piece of shown) {
    lines.push(piece.id + ' ' + store.cellCount(piece));
  }
  return lines;
}

function queryHint(state) {
  const candidate = ranking.findHint(state);
  if (candidate === null) {
    return ['HINT NONE'];
  }
  return ['HINT ' + candidate.piece.id + ' ' + candidate.x + ' ' +
          candidate.y + ' ' + candidate.rot + ' ' + candidate.count];
}

module.exports = { queryBoard, queryPiece, queryFree, queryTop, queryHint };
