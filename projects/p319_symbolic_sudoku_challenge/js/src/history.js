"use strict";

const { indexOf, MAX_HISTORY } = require("./store");

function clearHistory(board) {
  board.history = [];
}

function record(board, row, col, previous, current, kind) {
  if (board.history.length >= MAX_HISTORY) {
    board.history.shift();
  }
  board.history.push({
    idx: indexOf(row, col),
    previous,
    current,
    kind,
  });
}

function undo(board, count) {
  let done = 0;
  while (done < count && board.history.length > 0) {
    const move = board.history.pop();
    board.cells[move.idx] = move.previous;
    board.undos += 1;
    done += 1;
  }
  return done;
}

module.exports = {
  clearHistory,
  record,
  undo,
};
