"use strict";

function checkCell(game, row, col) {
  return row >= 0 && row < game.n && col >= 0 && col < game.n;
}

function queryRow(game, row) {
  if (!checkCell(game, row, 0)) {
    return null;
  }
  return "ROW " + row + " " + game.board[row].join(" ");
}

function queryCol(game, col) {
  if (!checkCell(game, 0, col)) {
    return null;
  }
  const values = [];
  for (let row = 0; row < game.n; row += 1) {
    values.push(game.board[row][col]);
  }
  return "COL " + col + " " + values.join(" ");
}

function queryCell(game, row, col) {
  if (!checkCell(game, row, col)) {
    return null;
  }
  return "CELL " + row + " " + col + " " + game.board[row][col];
}

function countColor(game, color) {
  if (color < 0 || color >= game.colors) {
    return null;
  }
  let total = 0;
  for (const cells of game.board) {
    for (const value of cells) {
      if (value === color) {
        total += 1;
      }
    }
  }
  return total;
}

function findColor(game, color) {
  if (color < 0 || color >= game.colors) {
    return null;
  }
  const lines = [];
  for (let row = 0; row < game.n; row += 1) {
    for (let col = 0; col < game.n; col += 1) {
      if (game.board[row][col] === color) {
        lines.push("F " + row + " " + col);
      }
    }
  }
  return lines;
}

module.exports = { queryRow, queryCol, queryCell, countColor, findColor };
