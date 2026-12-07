"use strict";

const DR = [0, -1, 1, 0, 0];
const DC = [0, 0, 0, -1, 1];

function applyPress(grid, rows, cols, r, c) {
  for (let k = 0; k < 5; k += 1) {
    const nr = r + DR[k];
    const nc = c + DC[k];
    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
      grid[nr][nc] = 1 - grid[nr][nc];
    }
  }
}

function chase(grid, rows, cols, mask) {
  const presses = [];
  const work = [];
  for (let r = 0; r < rows; r += 1) {
    work.push(grid[r].slice());
  }
  for (let c = 0; c < cols; c += 1) {
    if ((mask >> c) & 1) {
      applyPress(work, rows, cols, 0, c);
      presses.push([0, c]);
    }
  }
  for (let r = 0; r < rows - 1; r += 1) {
    for (let c = 0; c < cols; c += 1) {
      if (work[r][c] === 1) {
        applyPress(work, rows, cols, r + 1, c);
        presses.push([r + 1, c]);
      }
    }
  }
  for (let c = 0; c < cols; c += 1) {
    if (work[rows - 1][c] === 1) {
      return null;
    }
  }
  return presses;
}

function better(candidate, best) {
  if (best === null) {
    return true;
  }
  if (candidate.length !== best.length) {
    return candidate.length < best.length;
  }
  for (let i = 0; i < candidate.length; i += 1) {
    if (candidate[i][0] !== best[i][0]) {
      return candidate[i][0] < best[i][0];
    }
    if (candidate[i][1] !== best[i][1]) {
      return candidate[i][1] < best[i][1];
    }
  }
  return false;
}

function solveBoard(board) {
  let best = null;
  const limit = 1 << board.cols;
  for (let mask = 0; mask < limit; mask += 1) {
    const candidate = chase(board.cells, board.rows, board.cols, mask);
    if (candidate !== null && better(candidate, best)) {
      best = candidate;
    }
  }
  return best;
}

function solveReport(board) {
  const presses = solveBoard(board);
  if (presses === null) {
    return ["SOLVE NONE"];
  }
  const lines = [`SOLVE ${presses.length}`];
  for (const pair of presses) {
    lines.push(`PRESS ${pair[0]} ${pair[1]}`);
  }
  return lines;
}

module.exports = { applyPress, chase, better, solveBoard, solveReport };
