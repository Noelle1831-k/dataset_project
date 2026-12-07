"use strict";

const store = require("./store");

function cellQuery(game, r, c) {
  if (!store.inBounds(game, r, c)) {
    return "ERR BOUNDS";
  }
  const color = store.getCell(game, r, c);
  return "CELL " + r + " " + c + " " + color;
}

function stateQuery(game) {
  return "STATE rows=" + game.rows + " cols=" + game.cols +
    " moves=" + game.moves + " level=" + game.level +
    " score=" + game.score + " cleared=" + game.totalCleared +
    " target=" + game.target + " maxcombo=" + game.maxCombo +
    " status=" + store.statusText(game);
}

function dimensions(game) {
  return { rows: game.rows, cols: game.cols };
}

function boardColors(game) {
  const colors = [];
  for (let r = 0; r < game.rows; r += 1) {
    for (let c = 0; c < game.cols; c += 1) {
      colors.push(game.board[r][c]);
    }
  }
  return colors;
}

module.exports = {
  cellQuery,
  stateQuery,
  dimensions,
  boardColors
};
