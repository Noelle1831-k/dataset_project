"use strict";

function activeCells(board) {
  const cells = [];
  for (let r = 0; r < board.rows; r += 1) {
    for (let c = 0; c < board.cols; c += 1) {
      if (board.cells[r][c] === 1) {
        cells.push([r, c]);
      }
    }
  }
  return cells;
}

function countReport(board) {
  const on = activeCells(board).length;
  const total = board.rows * board.cols;
  return `COUNT on=${on} off=${total - on} total=${total}`;
}

function rowString(board, r) {
  let digits = "";
  for (let c = 0; c < board.cols; c += 1) {
    digits += String(board.cells[r][c]);
  }
  return digits;
}

function renderState(board) {
  const lines = [`STATE ${board.rows} ${board.cols}`];
  for (let r = 0; r < board.rows; r += 1) {
    lines.push(rowString(board, r));
  }
  return lines;
}

module.exports = { activeCells, countReport, rowString, renderState };
